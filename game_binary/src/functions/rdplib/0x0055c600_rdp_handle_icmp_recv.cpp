// 0x0055c600 rdp_handle_icmp_recv
#include <stdlib.h>  // free (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" char* __stdcall inet_ntoa(unsigned long);   // 0x0056cf6c _inet_ntoa@4 (library_names.h:141; WSOCK32 linker stub)
extern "C" unsigned short __stdcall ntohs(unsigned short);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub)
extern "C" unsigned short __stdcall htons(unsigned short);   // 0x0056cf84 _htons@4 (library_names.h:145; WSOCK32 linker stub)
// connhash_lock 0x00561ab0 (rdplib.h)
// connection_handle_icmp 0x0055e7e0 (rdplib.h)
// fast_malloc 0x005611b0 (rdplib.h)
// msg_arrival_init_disconnect_msg 0x00561510 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// msg_arrival_prepare_for_rxq 0x00561450 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)
// usemaphore_increment 0x00561d30 (rdplib.h)
// connection_recalc_event_timeout 0x0055e1a0 (rdplib.h)
// pqueue_resort_by_link 0x00561820 (rdplib.h)
// pqueue_peek_head 0x005618d0 (rdplib.h)
// connhash_subref 0x00561c20 (rdplib.h)
// pqueue_remove_by_link 0x005616b0 (rdplib.h)
// connection_destroy 0x0055e180 (rdplib.h)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);  // 0x005e3138 EnterCriticalSection
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);  // 0x005e313c LeaveCriticalSection

extern "C" char* __cdecl strcpy(char*, const char*);
#pragma intrinsic(strcpy)
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)
extern "C" int __cdecl memcmp(const void*, const void*, unsigned int);
#pragma intrinsic(memcmp)
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

// label: Winsock's sockaddr_in, declared here because the build declares its Winsock calls itself (library_names.h) and
// includes no <windows.h>; <winsock.h> brings <windows.h> in (measured on UdpManager's ActualSendHelper).
// iphdr and udphdr: the IP and UDP headers inside an ICMP error message; no header in the build defines them.
struct SockAddr_rdp { short sin_family; short sin_port; int sin_addr; int sin_zero[2]; };   // Winsock's sockaddr_in
struct udphdr { unsigned short sport, dport, len, cksum; };
struct iphdr { unsigned char vhl, tos; unsigned short tlen, id, frag;
               unsigned char ttl, proto; unsigned short sum;
               unsigned int saddr, daddr; };

#pragma optimize("t", on)
// 0x0055c600
void __cdecl rdp_handle_icmp_recv(rdp_t* rdp, char* packet_data, int packet_size, int sender_addr)   // the address stays int: rdp-main2's sockaddr_in* needs a type in rdplib.h, and that alone builds 0 of 4
{
    char ip_buffer[20];
    timeout_data event_time;
    SockAddr_rdp key;

    if (packet_size == 0xffffffff) return;
    rdp->bytes_recvd += packet_size + 0x1c;
    if ((int)packet_size < 0x1c) return;

    unsigned short ho16 = (((iphdr*)packet_data)->vhl & 0xf) << 2;   // the outer IP header's length
    int header_offset = ho16;   // the ICMP header: type, code, ...; the original IP header follows at +8
    if (packet_size < (unsigned int)(header_offset + 8)) return;

    unsigned char t = packet_data[header_offset];   // the ICMP type
    if (t < 3) return;
    if (!(t <= 4 || t == 0xb)) return;
    if (packet_size < (unsigned int)(header_offset + 0x1c)) return;

    iphdr* inner = (iphdr*)(packet_data + header_offset + 8);   // the IP header the error carries back
    unsigned short so16 = (inner->vhl & 0xf) << 2;
    int subheader_offset = so16 + header_offset;
    if (packet_size < (unsigned int)(subheader_offset + 0x10)) return;
    if (inner->proto != 0x11) return;   // UDP

    udphdr* udpHeader = (udphdr*)(packet_data + (subheader_offset + 8));
    unsigned int* phdr = &inner->saddr;   // saddr, daddr
    short sub8 = (short)udpHeader->sport;
    if (sub8 != ((SockAddr_rdp*)&rdp->local_udp_addr)->sin_port &&
        sub8 != ((SockAddr_rdp*)&rdp->trace_local_addr)->sin_port) return;

    strcpy(ip_buffer, inet_ntoa(((SockAddr_rdp*)sender_addr)->sin_addr));   // 0x0056cf6c
    strcpy(ip_buffer, inet_ntoa(phdr[0]));   // 0x0056cf6c
    strcpy(ip_buffer, inet_ntoa(phdr[1]));   // 0x0056cf6c

    ntohs(udpHeader->sport);   // 0x0056cf66
    ntohs(udpHeader->dport);   // 0x0056cf66

    unsigned short sub8b = udpHeader->sport;
    unsigned char context_value = 0;
    if (sub8b == (unsigned short)((SockAddr_rdp*)&rdp->trace_local_addr)->sin_port) {
        unsigned short ln = udpHeader->len;
        unsigned int h18 = phdr[1];
        unsigned int h14 = phdr[0];
        unsigned short sub_a = udpHeader->dport;
        int sum = (h14 >> 0x10) + ln + (h18 >> 0x10) + udpHeader->cksum
                         + (h14 & 0xffff) + (h18 & 0xffff)
                         + inner->proto + udpHeader->len + sub_a + sub8b;
        int checksum = (sum >> 0x10) + (int)(sum & 0xffff);
        checksum += (checksum >> 0x10);
        int iv = (checksum & 0xff) + (checksum >> 8);
        context_value = ~(unsigned char)((iv >> 8) + iv);
        unsigned short newport = htons(ntohs(sub_a) & 0x7fff);   // 0x0056cf84 / 0x0056cf66
        udpHeader->dport = newport;
    }

    memset(&key, 0, sizeof(key));
    key.sin_family = 2;
    key.sin_port = udpHeader->dport;
    key.sin_addr = (int)phdr[1];

    int conn = (int)connhash_lock(&rdp->addr_map, &key);   // 0x00561ab0
    if (conn != 0) {
        connection_t* c = (connection_t*)conn;
        connection_handle_icmp((connection_t*)conn, (packet_data[header_offset]), (packet_data[header_offset + 1]),((short)udpHeader->sport == ((SockAddr_rdp*)&rdp->trace_local_addr)->sin_port),(context_value), (int*)(sender_addr));   // 0x0055e7e0

        if (c->tx_connected == 0 && c->tx_enqueued_disconnect_msg == 0) {
            void* node = fast_malloc(sizeof(msg_arrival_t));   // 0x005611b0
            msg_arrival_init_disconnect_msg((msg_arrival_t*)(node), (connection_t*)conn);   // 0x00561510
            connection_t* m = ((msg_arrival_t*)node)->sender;
            if (m == 0 || m->cn_closed == 0) {
                msg_arrival_prepare_for_rxq((msg_arrival_t*)(node));   // 0x00561450
                EnterCriticalSection(&rdp->message_rxq_mutex); // 0x005e3138
                list_t* head = &rdp->message_rxq.list;
                int nxt;
                if (rdp->message_rxq.list.head != 0)
                    nxt = (int)rdp->message_rxq.list.head->item;
                else
                    nxt = 0;
                ((msg_arrival_t*)node)->enqueue_time = 0;
                list_add_tail(head, (rdp_link_t*)(node));   // 0x00561dd0
                if (nxt == 0)
                    usemaphore_increment(&rdp->receive_semaphore);   // 0x00561d30
                LeaveCriticalSection(&rdp->message_rxq_mutex); // 0x005e313c
            } else {
                fast_free(node);
            }
            c->tx_enqueued_disconnect_msg = 1;
        }

        rdp_t* cm = c->cn_rdp;
        connection_recalc_event_timeout((connection_t*)conn, &event_time);   // 0x0055e1a0
        void* cs = &cm->conn_eventq.lock;
        EnterCriticalSection(cs); // 0x005e3138
        timeout_data* dst = &c->cn_event_time;
        if (memcmp(dst, &event_time, 8) != 0) {
            timeout_data t2 = event_time;
            *dst = t2;
            pqueue_resort_by_link(&cm->conn_eventq.q, &c->cn_event_queue_link);   // 0x00561820
            pqueue_peek_head(&cm->conn_eventq.q);   // 0x005618d0
        }
        LeaveCriticalSection(cs); // 0x005e313c

        rdp_t* cm2 = c->cn_rdp;
        LeaveCriticalSection(&c->cn_lock); // 0x005e313c
        void* rem = ((void*)connhash_subref(&cm2->addr_map, (connection_t*)(conn)));   // 0x00561c20
        if (rem != 0) {
            EnterCriticalSection(&cm2->conn_eventq.lock); // 0x005e3138
            pqueue_remove_by_link(&cm2->conn_eventq.q, &((connection_t*)rem)->cn_event_queue_link);   // 0x005616b0
            LeaveCriticalSection(&cm2->conn_eventq.lock); // 0x005e313c
            connection_destroy((connection_t*)(rem));   // 0x0055e180
            free(rem);  // 0x005c7bed
        }
    }
}
#pragma optimize("", on)
