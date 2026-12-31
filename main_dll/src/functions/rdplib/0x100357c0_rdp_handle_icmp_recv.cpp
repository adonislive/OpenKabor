#include <stdlib.h>
#include <string.h>
#include "rdplib.h"

struct udphdr { unsigned short sport, dport, len, cksum; };
struct iphdr { unsigned char vhl, tos; unsigned short tlen, id, frag;
               unsigned char ttl, proto; unsigned short sum;
               in_addr saddr, daddr; };

// 0x100357c0 rdp_handle_icmp_recv (the Mac client's name) -- an ICMP message came in: finds the connection of the packet that it is about, and hands
// it to connection_handle_icmp. Only unreachable, source quench and TTL expired, and only for UDP
void __cdecl rdp_handle_icmp_recv(rdp_t* rdp, char* packet_data, int packet_size, sockaddr_in* sender_addr)
{
    char ip_buffer[20];
    timeout_data event_time;
    sockaddr_in key;

    if (packet_size == -1) return;
    rdp->bytes_recvd += packet_size + IP_UDP_HEADER_SIZE;
    if (packet_size < 0x1c) return;   // an IP header and an ICMP header

    unsigned short outer_header_size = (((iphdr*)packet_data)->vhl & 0xf) << 2;   // the outer IP header's length
    int header_offset = outer_header_size;   // the ICMP header; the original IP header follows at +8
    if (packet_size < (unsigned int)(header_offset + 8)) return;   // the ICMP header

    unsigned char icmp_type = packet_data[header_offset];   // the ICMP type
    if (icmp_type < 3) return;
    if (!(icmp_type <= 4 || icmp_type == 0xb)) return;
    if (packet_size < (unsigned int)(header_offset + 0x1c)) return;   // and the original IP header

    iphdr* inner = (iphdr*)(packet_data + header_offset + 8);   // the IP header the error carries back
    unsigned short inner_header_size = (inner->vhl & 0xf) << 2;
    int subheader_offset = inner_header_size + header_offset;
    if (packet_size < (unsigned int)(subheader_offset + 0x10)) return;   // and the original UDP header
    if (inner->proto != IPPROTO_UDP) return;

    udphdr* udpHeader = (udphdr*)(packet_data + (subheader_offset + 8));
    in_addr* inner_addrs = &inner->saddr;   // saddr, daddr
    short signed_source_port = udpHeader->sport;
    if (signed_source_port != (short)rdp->local_udp_addr.sin_port &&
        signed_source_port != (short)rdp->trace_local_addr.sin_port) return;

    strcpy(ip_buffer, inet_ntoa(sender_addr->sin_addr));
    strcpy(ip_buffer, inet_ntoa(inner_addrs[0]));
    strcpy(ip_buffer, inet_ntoa(inner_addrs[1]));

    ntohs(udpHeader->sport);
    ntohs(udpHeader->dport);

    unsigned short source_port = udpHeader->sport;
    unsigned char probe_index = 0;
    if (source_port == rdp->trace_local_addr.sin_port) {
        // A traceroute's packet. Its one byte of data, the place in trace_probes, doesn't come back; it is worked out from the UDP checksum.
        unsigned short udp_length = udpHeader->len;
        unsigned int dest_addr = inner_addrs[1].s_addr;
        unsigned int source_addr = inner_addrs[0].s_addr;
        unsigned short dest_port = udpHeader->dport;
        int sum = (source_addr >> 0x10) + udp_length + (dest_addr >> 0x10) + udpHeader->cksum
                         + (source_addr & 0xffff) + (dest_addr & 0xffff)
                         + inner->proto + udpHeader->len + dest_port + source_port;
        int checksum = (sum >> 0x10) + (sum & 0xffff);
        checksum += (checksum >> 0x10);
        int byte_sum = (checksum & 0xff) + (checksum >> 8);
        probe_index = ~((byte_sum >> 8) + byte_sum);
        unsigned short connection_port = htons(ntohs(dest_port) & 0x7fff);
        udpHeader->dport = connection_port;
    }

    memset(&key, 0, sizeof(key));
    key.sin_family = AF_INET;
    key.sin_port = udpHeader->dport;
    key.sin_addr = inner_addrs[1];

    connection_t* c = connhash_lock(&rdp->addr_map, &key);
    if (c != 0) {
        connection_handle_icmp(c, packet_data[header_offset], packet_data[header_offset + 1],
                               udpHeader->sport == rdp->trace_local_addr.sin_port,
                               probe_index, sender_addr);

        if (c->tx_connected == 0 && c->tx_enqueued_disconnect_msg == 0) {
            msg_arrival_t* message = (msg_arrival_t*)fast_malloc(sizeof(msg_arrival_t));
            msg_arrival_init_disconnect_msg(message, c);
            connection_t* sender = message->sender;
            if (sender == 0 || sender->cn_closed == 0) {
                EnterCriticalSection(&rdp->message_rxq_mutex);
                list_t* queue = &rdp->message_rxq.list;
                void* first = list_peek_head(queue);
                message->enqueue_time = 0;
                list_add_tail(queue, message);
                if (first == 0)
                    usemaphore_increment(&rdp->receive_semaphore);
                LeaveCriticalSection(&rdp->message_rxq_mutex);
            } else {
                fast_free(message);
            }
            c->tx_enqueued_disconnect_msg = 1;
        }

        rdp_t* resort_rdp = c->cn_rdp;
        connection_recalc_event_timeout(c, &event_time);
        umutex_t* queue_lock = &resort_rdp->conn_eventq.lock;
        EnterCriticalSection(queue_lock);
        timeout_data* conn_time = &c->cn_event_time;
        if (memcmp(conn_time, &event_time, 8) != 0) {
            timeout_data new_time = event_time;
            *conn_time = new_time;
            pqueue_resort_by_link(&resort_rdp->conn_eventq.q, &c->cn_event_queue_link);
            pqueue_peek_head(&resort_rdp->conn_eventq.q);
        }
        LeaveCriticalSection(queue_lock);

        rdp_t* unlock_rdp = c->cn_rdp;
        LeaveCriticalSection(&c->cn_lock);
        connection_t* removed = connhash_subref(&unlock_rdp->addr_map, c);
        if (removed != 0) {
            EnterCriticalSection(&unlock_rdp->conn_eventq.lock);
            pqueue_remove_by_link(&unlock_rdp->conn_eventq.q, &removed->cn_event_queue_link);
            LeaveCriticalSection(&unlock_rdp->conn_eventq.lock);
            connection_destroy(removed);
            free(removed);
        }
    }
}
