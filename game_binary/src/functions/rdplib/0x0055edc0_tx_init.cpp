// 0x0055edc0 tx_init
// Source shape: memset for BOTH 0x9a8 (16 bytes) and 0x950 (20 bytes)

#include <stdlib.h>  // srand, rand (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" unsigned short __stdcall ntohs(unsigned short);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub)
extern "C" unsigned short __stdcall htons(unsigned short);   // 0x0056cf84 _htons@4 (library_names.h:145; WSOCK32 linker stub)
// bitarray_clear 0x00564560 (rdplib.h)
// list_init 0x00561d50 (rdplib.h)
// bandwidth_init 0x00564420 (rdplib.h)
// timeout_init 0x00564220 (rdplib.h)

extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

#pragma optimize("gt", on)
// 0x0055edc0
void __cdecl tx_init(connection_t* c, rdp_t* rdp, short* addressInfo)   // the address stays ours: Mac's and rdp-main2's sockaddr* needs a type in rdplib.h, and that alone builds 0 of 4
{
    srand(((int)time_get_ms() /* 0x00562fe0 */));  // 0x005c71b3

    c->tx_remote_addr = *(addr16*)addressInfo;

    memset(&c->trace_remote_addr, 0, 0x10);

    unsigned short addressFamily = (unsigned short)((sockaddr_ipx*)addressInfo)->sa_family;   // every address starts with its family
    switch (addressFamily) {
    case 2:
        c->tx_socket = rdp->udp_socket;
        c->trace_remote_addr = *(addr16*)addressInfo;
        {
            unsigned short* trace_port = (unsigned short*)((char*)&c->trace_remote_addr + 2);   // label: the sockaddr_in's port (+2); rdplib.h has no sockaddr_in
            unsigned short port = ntohs(*trace_port);   // 0x0056cf66
            *trace_port = htons((unsigned short)(port | 0x8000));   // 0x0056cf84
        }
        break;
    case 6:
        c->tx_socket = rdp->ipx_socket;
        break;
    case 0x45:
        c->tx_socket = -1;
        break;
    }

    c->trace_socket = rdp->trace_socket;

    int rnd = rand();  // 0x005c71c0
    c->tx_next_msgid = (unsigned short)rnd;
    c->tx_acked_thru = (unsigned short)(rnd - 1);
    c->tx_next_seqnum = 0;
    c->tx_next_fragid = 0;

    c->tx_time_last_guaranteed_send = ((int)time_get_ms() /* 0x00562fe0 */);
    bitarray_clear(&c->tx_outstanding_packet_mask);   // 0x00564560
    list_init((list_t*)&c->tx_outstanding_packets);   // 0x00561d50
    list_init((list_t*)&c->tx_virgin_packets);   // 0x00561d50
    list_init((list_t*)&c->tx_delayed_packets);   // 0x00561d50
    bandwidth_init(&c->tx_bandwidth);   // 0x00564420

    c->tx_send_buffer_size = 0x1f40;
    memset(c->tx_guaranteed_stream_seqnum, 0, 0x14);

    c->tx_time_since_bandwidth_change = ((int)time_get_ms() /* 0x00562fe0 */);
    c->tx_modem = 0;

    timeout_init(&c->tx_rt_tracker, 0x1f4, 1);   // 0x00564220

    c->tx_syn_sent = 0;
    c->tx_syn_acked = 0;
    c->tx_syn_msgid = c->tx_next_msgid;
    c->tx_fin_sent = 0;
    c->tx_fin_acked = 0;
    c->tx_fin_msgid = 0;
    c->tx_connected = 1;
    c->tx_stopped = 0;
    c->tx_disconnect_reason = 0;
    c->tx_enqueued_disconnect_msg = 0;
    c->tx_max_message_age = 10000;
    c->tx_max_service_outage = 10000;
    c->tx_delayed_ack = 0;
    c->tx_ack_time = 0;
    c->tx_last_rt_time = 0;
    c->tx_all_acked_event = 0;
    c->tx_all_acked = 0;
    c->trace_udp_ttl = rdp->udp_socket_ttl;
}
#pragma optimize("s", on)
