#include <stdio.h>
#include <stdlib.h>
#include "rdplib.h"

static unsigned int __inline rdp_verify_crc(unsigned int* buf, unsigned int len)
{
    unsigned long crc;
    if (len >= 6) {
        len -= 4;
        crc = *(unsigned long*)((char*)buf + len); crc = ntohl(crc);
        if (crc == rdp_crc(0, (const char*)(buf), len)) {
            return len;
        }
    }
    return 0;
}

// format_sockaddr (0x10036b00), expanded here (our name)
static __inline void address_to_string(char* output, sockaddr* address)
{
    char nodebuf[16];   // nothing fills this
    char netbuf[16];    // or this
    switch (address->sa_family) {
    case AF_INET:
        sprintf(output, "AF_INET %s:%u", inet_ntoa(((sockaddr_in*)address)->sin_addr), (unsigned)ntohs(((sockaddr_in*)address)->sin_port));
        break;
    case AF_IPX:
        sprintf(output, "AF_IPX %s:%s:%u", nodebuf, netbuf, ((sockaddr_ipx*)address)->sa_socket);
        break;
    case AF_COMPORT:   // a serial line
        sprintf(output, "AF_COMPORT %u", ((sockaddr_com*)address)->scom_port);
        break;
    default:
        sprintf(output, "unknown address family (%u)", address->sa_family);
        break;
    }
}

// 0x10035280 rdp_handle_data_recv (the Mac client's name) -- takes in a packet: decrypts it, checks its CRC and finds its connection, or makes one for
// a SYN; without one it answers with a reset. A packet that begins with 0xffff belongs to no connection: the rest of it goes to the program
// as it is. Its CRC isn't checked, nor is that of a packet under 6 bytes. Returns 1 for the packet with which rdp_destroy wakes the thread, else 0.
// Mistake of the DLL: with encryption a packet of a wrong size is only logged
unsigned int __cdecl rdp_handle_data_recv(rdp_t* rdp, char* packet_data, int packet_size, sockaddr* sender_addr)
{
    unsigned int result = 0;
    connection_t* connection;
    msg_arrival_t* msg_entry;
    connection_t* removed;
    int cmp;

    if (packet_size < 2) {
        goto done;
    }
    if ((((sockaddr_in*)sender_addr)->sin_family == AF_INET
         && ((sockaddr_in*)sender_addr)->sin_port == rdp->local_udp_addr.sin_port
         && ((sockaddr_in*)sender_addr)->sin_addr.s_addr == htonl(INADDR_LOOPBACK))
        || (cmp = memcmp(sender_addr, &rdp->local_ipx_addr, 0x10)) == 0) {   // an IPX address has only 14 bytes; the bytes need cmp
        if (packet_size == 4) {   // one that wakes the thread: rdp_destroy sends a 1, rdp_resort a 0
            result = *(unsigned int*)packet_data;
            goto done;
        }
        goto from_localhost;   // counted here, or without the goto behind the count, the bytes differ
    }
    {
        connection = 0;
        rdp->bytes_recvd += packet_size + IP_UDP_HEADER_SIZE;
        if (rdp->encrypt != 0) {
            if ((packet_size & 7) == 0 && packet_size != 0) {
                rdp_decode(packet_data, packet_size / 8);
                unsigned char pad = packet_data[packet_size - 1] & 0xf;
                packet_size = pad > 8 ? 0 : packet_size - pad;   // usend adds 1 to 8 bytes
            } else {
                char address_string[64];
                address_to_string(address_string, sender_addr);
                discard_log_append("%s invalid size (%u)\n", address_string, packet_size);
                g_rdp_stat->discarded_bad_size++;   // 0x1005aacc
            }
        }
        if (rdp->crc != 0 || rdp->encrypt != 0) {
            if (packet_size >= 6 && ntohs(*(unsigned short*)packet_data) != 0xffff) {
                packet_size = rdp_verify_crc((unsigned int*)packet_data, packet_size);
                if (packet_size == 0) {
                    char address_string[64];
                    address_to_string(address_string, sender_addr);
                    discard_log_append("%s illegal message\n", address_string);
                    g_rdp_stat->discarded_bad_crc++;   // 0x1005aacc
                    goto done;
                }
            }
        }
        if (packet_size < 2) {
            goto done;
        }
        unsigned short firstWord = ntohs(*(unsigned short*)packet_data);
        if (firstWord == 0xffff) {
            int data_size = packet_size - 2;
            msg_entry = (msg_arrival_t*)fast_malloc(data_size + sizeof(msg_arrival_t));   // Mistake of the DLL: not tested, and above 0x20c bytes it can be 0
            memset(msg_entry, 0, sizeof(msg_arrival_t));
            msg_arrival_init(msg_entry, 0);
            msg_entry->size = data_size;
            msg_entry->options = 0xffff;
            memcpy(msg_arrival_get_data(msg_entry), packet_data + 2, data_size);
            msg_entry->from = *sender_addr;
            rdp_enqueue_arrival(rdp, msg_entry);
            goto done;
        }
        connection = connhash_lock(&rdp->addr_map, sender_addr);
        if (connection == 0) {
            if ((firstWord & RDP_FLAG_SYN) != 0) {
                if (rdp_connection_create_internal(rdp, &connection, sender_addr, 0) == 0) {
                    g_rdp_stat->connection_accepts++;   // 0x1005aacc
                } else {
                    g_rdp_stat->connection_accept_failures++;   // 0x1005aacc
                }
            } else {
                g_rdp_stat->packets_without_connection++;   // 0x1005aacc
            }
        }
        if (connection != 0) {
            if (connection->cn_abort == 0) {
                rdp_handle_connection_recv(rdp, connection, packet_data, packet_size);
            }
            {
                connection_t* c = connection;   // the DLL's bytes need this copy
                rdp_t* owner = c->cn_rdp;
                LeaveCriticalSection(&c->cn_lock);
                removed = connhash_subref(&owner->addr_map, c);
                if (removed != 0) {
                    EnterCriticalSection(&owner->conn_eventq.lock);
                    pqueue_remove_by_link(&owner->conn_eventq.q, &removed->cn_event_queue_link);
                    LeaveCriticalSection(&owner->conn_eventq.lock);
                    connection_destroy(removed);
                    free(removed);
                }
            }
        } else {
            unsigned short reset_header[3];   // Mistake of the DLL: the third is sent without being set
            iov_t reset_iov;
            reset_header[0] = htons(RDP_FLAG_RESET);
            reset_header[1] = htons(0);
            reset_iov.data = reset_header;
            reset_iov.size = 6;
            usend(rdp->udp_socket, &reset_iov, 1, sender_addr, rdp->encrypt, rdp->crc);   // over UDP, also when the packet came by IPX
        }
        goto done;
    }
from_localhost:
    g_rdp_stat->discarded_invalid_localhost++;   // 0x1005aacc
    goto done;
done:
    return result;
}