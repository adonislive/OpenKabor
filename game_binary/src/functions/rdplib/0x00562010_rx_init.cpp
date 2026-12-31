// 0x00562010 rx_init
// Source shape: direct member access, memset's returns discarded; the 0x3da memset is
// split from the 0x58c store, and the source order follows the original's.

// bitarray_clear 0x00564560 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// list_init 0x00561d50 (rdplib.h)

extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

#pragma optimize("t", on)
// 0x00562010
void __cdecl rx_init(connection_t* c)
{
    memset(&c->stat, 0, sizeof(connection_stat));
    c->rx_received_all_thru = 0;
    c->rx_highest_received = 0;
    bitarray_clear(&c->rx_others_received);   // 0x00564560
    c->rx_msgid_count = 0;
    c->rx_time_last_arrival = ((int)time_get_ms() /* 0x00562fe0 */);
    c->rx_time_last_msgid_arrival = ((int)time_get_ms() /* 0x00562fe0 */);
    list_init((list_t*)&c->rx_reassembly_pool);   // 0x00561d50
    c->rx_recent_seqnum_history = (unsigned __int64)-1;
    c->rx_best_effort_stream_seqnum_reset = 0;
    c->rx_syn_recvd = 0;
    c->rx_fin_recvd = 0;
    c->rx_fin_storage = 0;
    c->rx_highest_seqnum_received = 0xffff;
    memset(c->rx_guaranteed_stream_seqnum, 0, sizeof(c->rx_guaranteed_stream_seqnum));
    memset(c->rx_best_effort_stream_seqnum, 0, sizeof(c->rx_best_effort_stream_seqnum));
    sequencer_t* listPtr = c->rx_sequencer;
    int loopCount = 20;
    do {
        list_init((list_t*)listPtr);   // 0x00561d50
        listPtr++;
        loopCount--;
    } while (loopCount != 0);
    c->trace_probes = 0;
    c->trace_en_route = 0;
    c->trace_time = ((int)time_get_ms() /* 0x00562fe0 */);
    c->trace_next_ttl = 1;
    c->trace_max_ttl = 0x1e;
    c->trace_pass = 0;
    c->trace_next_index = 0;
    c->rx_connect_trace = 0;
    c->rx_connect_count = 0;
    c->rx_icmp_received = 0;
}
