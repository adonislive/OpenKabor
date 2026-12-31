#include <stdio.h>  // sprintf (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// Source shape: the localhost counter tail is OUT OF LINE at the function end (goto L_lh)
// 0x0055be40 rdp_handle_data_recv

extern "C" int memcmp(const void*, const void*, unsigned int);
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memcmp, memcpy, memset)

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);


extern "C" unsigned long __stdcall htonl(unsigned long);   // 0x0056cf7e _htonl@4 (library_names.h:144; WSOCK32 linker stub)
// rdp_decode 0x00562f90 (rdplib.h)
extern "C" int __stdcall ntohs(unsigned short);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub; this file's types kept)
extern "C" int __stdcall inet_ntoa(int);   // 0x0056cf6c _inet_ntoa@4 (library_names.h:141; WSOCK32 linker stub; this file's types kept)
// discard_log_append 0x00563000 (rdplib.h)
extern "C" unsigned long __stdcall ntohl(unsigned long);   // 0x0056cfd2 _ntohl@4 (library_names.h:158; WSOCK32 linker stub)
// rdp_crc 0x00562c90 (rdplib.h)
// fast_malloc 0x005611b0 (rdplib.h)
// msg_arrival_init 0x00561410 (rdplib.h)
// msg_arrival_get_data 0x00561580 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// msg_arrival_prepare_for_rxq 0x00561450 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)
// usemaphore_increment 0x00561d30 (rdplib.h)
// connhash_lock 0x00561ab0 (rdplib.h)
// rdp_connection_create_internal 0x0055dbd0 (rdplib.h)
// connection_parse_and_validate_arrival 0x0055e330 (rdplib.h)
// connection_record_arrival 0x0055e5d0 (rdplib.h)
// msg_arrival_init_disconnect_msg 0x00561510 (rdplib.h)
// connection_recalc_event_timeout 0x0055e1a0 (rdplib.h)
// pqueue_resort_by_link 0x00561820 (rdplib.h)
// pqueue_peek_head 0x005618d0 (rdplib.h)
// rx_assemble 0x00562b80 (rdplib.h)
// rdp_handle_complete_arrival 0x0055bb90 (rdplib.h)
// connhash_subref 0x00561c20 (rdplib.h)
// pqueue_remove_by_link 0x005616b0 (rdplib.h)
// connection_destroy 0x0055e180 (rdplib.h)
extern "C" void __cdecl free(void *);  // 0x005c7bed _free (the library_names.h prototype)

#define NETSTAT_INC(BASE) { \
    unsigned __int64* _np = (unsigned __int64*)(BASE); \
    *_np = *_np + 1; }

// label: Winsock's sockaddr_in, declared here because the build declares its Winsock calls itself (library_names.h) and
// includes no <windows.h>; <winsock.h> brings <windows.h> in (measured on UdpManager's ActualSendHelper).
struct SockAddr_rdp { short sin_family; short sin_port; int sin_addr; int sin_zero[2]; };   // Winsock's sockaddr_in

#pragma optimize("gty", on)
static unsigned int __inline rdp_verify_crc(unsigned int* buf, unsigned int len)
{
    unsigned int good = 0; unsigned long crc;
    if (len >= 6) {
        good = len - 4;
        crc = *(unsigned long*)((char*)buf + good); crc = ntohl(crc);   // 0x0056cfd2
        if (crc != (unsigned long)rdp_crc(0, (const char*)(buf), good)) {   // 0x00562c90
            good = 0;
        }
    }
    return good;
}
// 0x0055be40 rdp_handle_data_recv
unsigned int rdp_handle_data_recv(rdp_t* rdp, char* packet_data,
                                               int packet_size, unsigned char* sender_addr)   // the address stays unsigned char*: Mac's and rdp-main2's sockaddr* needs a type in rdplib.h, and that alone builds 0 of 4
{
    unsigned int result = 0;
    int connection;
    int packet_processed;
    int validation_result;
    int connection_info[4];
    unsigned int packet_header[6];   // label: an rdp_header_t (connection_parse_and_validate_arrival fills it), read here as words as the original does: options in [0], header_size at +0x12, data_size at +0x14
    char address_string[80];
    unsigned __int64* counter_ptr;
    int item;
    int* msg_entry;
    int* conn_entry;
    int conn_ptr;
    unsigned short firstWord;
    int fam;
    int cmp;
    unsigned char pad;

    if ((int)packet_size < 2) {
        goto Lret;
    }
    if ((((SockAddr_rdp*)sender_addr)->sin_family == 2   // from our own UDP port on 127.0.0.1, or from our IPX address: the wake-up
         && ((SockAddr_rdp*)sender_addr)->sin_port == ((SockAddr_rdp*)&rdp->local_udp_addr)->sin_port
         && (unsigned long)((SockAddr_rdp*)sender_addr)->sin_addr == htonl(0x7f000001))   // 0x0056cf7e
        || ((cmp = memcmp((short*)sender_addr, (short*)&rdp->local_ipx_addr, 0x10)), cmp == 0)) {
        if (packet_size == 4) {
            result = *(unsigned int*)packet_data;
            goto Lret;
        }
        goto L_lh;

    }
    {
        {
            connection = 0;
            packet_processed = 1;
            rdp->bytes_recvd = rdp->bytes_recvd + packet_size + 0x1c;
            if (rdp->encrypt != 0) {
                if ((packet_size & 7) == 0 && packet_size != 0) {
                    rdp_decode((void*)((int)packet_data), (int)packet_size / 8);   // 0x00562f90
                    {
                        unsigned int sz = packet_size;
                        pad = *((unsigned char*)packet_data + (sz - 1)) & 0xf;
                        if (pad > 8) { sz = 0; }
                        else { sz = sz - pad; }
                        packet_size = sz;
                    }
                } else {
                    fam = (unsigned short)((sockaddr_ipx*)sender_addr)->sa_family;
                    switch (fam) {
                    case 2:
                        sprintf(address_string, "AF_INET %s:%u",  // 0x005c5f6c; 0x006266fc
                                     inet_ntoa(((SockAddr_rdp*)sender_addr)->sin_addr),   // 0x0056cf6c
                                     ntohs(((SockAddr_rdp*)sender_addr)->sin_port) & 0xffff);   // 0x0056cf66
                        break;
                    case 6:
                        sprintf(address_string, "AF_IPX %s:%s:%u",  // 0x005c5f6c; 0x0062670c
                                     (int)(address_string + 0x40), (int)connection_info,
                                     ((sockaddr_ipx*)sender_addr)->sa_socket);
                        break;
                    case 0x45:
                        sprintf(address_string, "AF_COMPORT %u", (int)((sockaddr_com*)sender_addr)->scom_port);  // 0x005c5f6c; 0x0062671c
                        break;
                    default:
                        sprintf(address_string, "unknown address family (%u)", fam);  // 0x005c5f6c; 0x0062672c
                        break;
                    }
                    discard_log_append("%s invalid size (%u)\n", address_string, packet_size);   // 0x006266e4
                    NETSTAT_INC(&g_rdp_stat->discarded_bad_size);
                }
            }
            if (rdp->crc != 0 || rdp->encrypt != 0) {
                if ((int)packet_size >= 6
                    && (firstWord = (unsigned short)ntohs(*(unsigned short*)packet_data)) != 0xffff) {   // 0x0056cf66
                    packet_size = rdp_verify_crc((unsigned int*)packet_data, packet_size);
                    if (packet_size == 0) {
                        fam = (unsigned short)((sockaddr_ipx*)sender_addr)->sa_family;
                        switch (fam) {
                        case 2:
                            sprintf(address_string, "AF_INET %s:%u",  // 0x005c5f6c; 0x006266fc
                                         inet_ntoa(((SockAddr_rdp*)sender_addr)->sin_addr),   // 0x0056cf6c
                                         ntohs(((SockAddr_rdp*)sender_addr)->sin_port) & 0xffff);   // 0x0056cf66
                            break;
                        case 6:
                            sprintf(address_string, "AF_IPX %s:%s:%u",  // 0x005c5f6c; 0x0062670c
                                         (int)connection_info, (int)(address_string + 0x40),
                                         ((sockaddr_ipx*)sender_addr)->sa_socket);
                            break;
                        case 0x45:
                            sprintf(address_string, "AF_COMPORT %u", (int)((sockaddr_com*)sender_addr)->scom_port);  // 0x005c5f6c; 0x0062671c
                            break;
                        default:
                            sprintf(address_string, "unknown address family (%u)", fam);  // 0x005c5f6c; 0x0062672c
                            break;
                        }
                        discard_log_append("%s illegal message\n", address_string);   // 0x006266d0
                        NETSTAT_INC(&g_rdp_stat->discarded_bad_crc);
                        goto Lret;
                    }
                }
            }
            if ((int)packet_size < 2) {
                goto Lret;
            }
            firstWord = (unsigned short)ntohs(*(unsigned short*)packet_data);   // 0x0056cf66
            if (firstWord == 0xffff) {
                int n = packet_size - 2;
                msg_entry = (int*)fast_malloc(n + sizeof(msg_arrival_t));   // 0x005611b0
                memset(msg_entry, 0, sizeof(msg_arrival_t));
                msg_arrival_init((msg_arrival_t*)msg_entry, (unsigned short)(char)(0));   // 0x00561410
                ((msg_arrival_t*)msg_entry)->size = n;
                ((msg_arrival_t*)msg_entry)->options = (unsigned short)0xffff;
                {
                    memcpy((void*)msg_arrival_get_data((msg_arrival_t*)msg_entry),   // 0x00561580
                           (void*)((int)packet_data + 2), n);
                }
                {
                    addr16* d16 = &((msg_arrival_t*)msg_entry)->from;
                    *d16 = *(struct addr16*)sender_addr;
                }
                if (((msg_arrival_t*)msg_entry)->sender != 0 && ((msg_arrival_t*)msg_entry)->sender->cn_closed != 0) {
                    fast_free((void*)((int)msg_entry));
                } else {
                    msg_arrival_prepare_for_rxq((msg_arrival_t*)msg_entry);   // 0x00561450
                    EnterCriticalSection(&rdp->message_rxq_mutex);
                    if (rdp->message_rxq.list.head != 0) item = (int)rdp->message_rxq.list.head->item;
                    else item = 0;
                    ((msg_arrival_t*)msg_entry)->enqueue_time = 0;
                    list_add_tail((list_t*)&rdp->message_rxq, (rdp_link_t*)((int)msg_entry));   // 0x00561dd0
                    if (item == 0) usemaphore_increment(&rdp->receive_semaphore);   // 0x00561d30
                    LeaveCriticalSection(&rdp->message_rxq_mutex);
                }
            } else {
                connection = (int)connhash_lock(&rdp->addr_map, (void*)((int)sender_addr));   // 0x00561ab0
                if (connection != 0) goto LAB_c338;
                if ((firstWord & 0x2000) != 0) {
                    rdp_connection_create_internal(rdp, (connection_t**)((int)&connection), (short*)((int)sender_addr), 0);   // 0x0055dbd0
                    NETSTAT_INC(&g_rdp_stat->connection_accepts);
                } else {
                    NETSTAT_INC(&g_rdp_stat->packets_without_connection);
                }
            }
            if (connection == 0) {
                goto Lret;
            }
LAB_c338:
            if (((connection_t*)connection)->cn_abort != 0) {
                goto Lret;
            }
            validation_result = connection_parse_and_validate_arrival((connection_t*)connection, (unsigned short*)((int)packet_data), packet_size, (rdp_header_t*)((int)packet_header));   // 0x0055e330
            time_get_ms();   // 0x00562fe0
            if (validation_result != 0) {
                short vflags = (short)packet_header[0];
                if ((vflags & 0x2000) != 0) {
                    NETSTAT_INC(&g_rdp_stat->bad_connection_attempts);
                }
            } else {
                connection_record_arrival((connection_t*)connection, (rdp_header_t*)((int)packet_header), (unsigned int*)((int)&packet_processed));   // 0x0055e5d0
                if (packet_processed != 0) {
                    rdp->duplicate_bytes_recvd = rdp->duplicate_bytes_recvd + packet_size + 0x1c;
                }
            }
            if (((connection_t*)connection)->tx_connected == 0 && ((connection_t*)connection)->tx_enqueued_disconnect_msg == 0) {
                int conn2 = connection;
                conn_entry = (int*)fast_malloc(sizeof(msg_arrival_t));   // 0x005611b0
                msg_arrival_init_disconnect_msg((msg_arrival_t*)conn_entry, (connection_t*)conn2);   // 0x00561510
                if (((msg_arrival_t*)conn_entry)->sender != 0 && ((msg_arrival_t*)conn_entry)->sender->cn_closed != 0) {
                    fast_free((void*)((int)conn_entry));
                } else {
                    msg_arrival_prepare_for_rxq((msg_arrival_t*)conn_entry);   // 0x00561450
                    EnterCriticalSection(&rdp->message_rxq_mutex);
                    if (rdp->message_rxq.list.head != 0) item = (int)rdp->message_rxq.list.head->item;
                    else item = 0;
                    ((msg_arrival_t*)conn_entry)->enqueue_time = 0;
                    list_add_tail((list_t*)&rdp->message_rxq, (rdp_link_t*)((int)conn_entry));   // 0x00561dd0
                    if (item == 0) usemaphore_increment(&rdp->receive_semaphore);   // 0x00561d30
                    LeaveCriticalSection(&rdp->message_rxq_mutex);
                }
                ((connection_t*)conn2)->tx_enqueued_disconnect_msg = 1;
            }
            {
                int conn3 = connection;
                rdp_t* rdpx = ((connection_t*)conn3)->cn_rdp;
                connection_recalc_event_timeout((connection_t*)connection, (timeout_data*)((int)connection_info));   // 0x0055e1a0
                EnterCriticalSection(&rdpx->conn_eventq.lock);
                timeout_data* dst30 = &((connection_t*)conn3)->cn_event_time;
                if (memcmp(dst30, connection_info, 8) != 0) {
                    timeout_data nev = *(timeout_data*)connection_info;
                    *dst30 = nev;
                    pqueue_resort_by_link(&rdpx->conn_eventq.q, &((connection_t*)conn3)->cn_event_queue_link);   // 0x00561820
                    pqueue_peek_head(&rdpx->conn_eventq.q);   // 0x005618d0
                }
                LeaveCriticalSection(&rdpx->conn_eventq.lock);
            }
            if (((connection_t*)connection)->tx_connected == 0) {
                NETSTAT_INC(&g_rdp_stat->packets_received_after_disconnect);
            } else if (((connection_t*)connection)->cn_closed != 0) {
                NETSTAT_INC(&g_rdp_stat->packets_received_after_close);
            } else {
                short hflags = (short)packet_header[0];
                if ((packet_header[0] & 1) == 0 && packet_processed == 0 && validation_result == 0) {
                    int data = (int)(*(unsigned int*)((char*)packet_header + 0x12) & 0xffff) + (int)packet_data;
                    if (*(short*)((char*)packet_header + 0x14) != 0 || (hflags & 0x4000) != 0) {
                        int* assembled = (int*)rx_assemble((connection_t*)connection, (rdp_header_t*)((int)packet_header), (char*)data);   // 0x00562b80
                        if (assembled != 0) rdp_handle_complete_arrival(rdp, (connection_t*)connection, (msg_arrival_t*)((int)assembled));   // 0x0055bb90
                    }
                }
            }
            item = (int)((connection_t*)connection)->cn_rdp;
            {
            int conn4 = connection;
            LeaveCriticalSection(&((connection_t*)connection)->cn_lock);
            conn_ptr = (int)connhash_subref(&((rdp_t*)item)->addr_map, (connection_t*)(conn4));   // 0x00561c20
            }
            if (conn_ptr != 0) {
                EnterCriticalSection(&((rdp_t*)item)->conn_eventq.lock);
                pqueue_remove_by_link(&((rdp_t*)item)->conn_eventq.q, &((connection_t*)conn_ptr)->cn_event_queue_link);   // 0x005616b0
                LeaveCriticalSection(&((rdp_t*)item)->conn_eventq.lock);
                connection_destroy((connection_t*)(conn_ptr));   // 0x0055e180
                free((void*)conn_ptr);  // 0x005c7bed
            }
            goto Lret;
        }
    }
L_lh:
    NETSTAT_INC(&g_rdp_stat->discarded_invalid_localhost);
    goto Lret;
Lret:
    return result;
}
