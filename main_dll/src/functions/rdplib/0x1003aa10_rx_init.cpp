#include "rdplib.h"

// 0x1003aa10 rx_init (the Mac client's name) -- sets up the receiving side of a new connection: nothing has come, the counters are 0 and the
// traceroute's fields are empty
void __cdecl rx_init(connection_t* c)
{
    memset(&c->stat, 0, sizeof(connection_stat));
    c->rx_received_all_thru = 0;
    c->rx_highest_received = 0;
    bitarray_clear(&c->rx_others_received);
    c->rx_msgid_count = 0;
    c->rx_time_last_arrival = time_get_ms();
    c->rx_time_last_msgid_arrival = time_get_ms();
    list_init(&c->rx_reassembly_pool, 0, 0x12, uint16_cmp);   // sorted by msg_arrival_t::fragid
    c->rx_recent_seqnum_history = (unsigned __int64)-1;   // as if all packets before number 0 had come
    c->rx_best_effort_stream_seqnum_reset = 0;
    c->rx_syn_recvd = 0;
    c->rx_fin_recvd = 0;
    c->rx_fin_storage = 0;
    c->rx_highest_seqnum_received = 0xffff;
    memset(c->rx_guaranteed_stream_seqnum, 0, sizeof(c->rx_guaranteed_stream_seqnum));
    memset(c->rx_best_effort_stream_seqnum, 0, sizeof(c->rx_best_effort_stream_seqnum));
    list_t* streamQueue = c->rx_sequencer;
    int streamsLeft = RDP_MAX_STREAMS;
    do {
        list_init(streamQueue, 0, 0x17, uint8_cmp);   // sorted by msg_arrival_t::stream_seqnum
        streamQueue++;
        streamsLeft--;
    } while (streamsLeft != 0);
    c->trace_probes = 0;
    c->trace_en_route = 0;
    c->trace_time = time_get_ms();
    c->trace_next_ttl = 1;
    c->trace_max_ttl = 30;
    c->trace_pass = 0;
    c->trace_next_index = 0;
    c->rx_connect_trace = 0;
    c->rx_connect_count = 0;
    c->rx_icmp_received = 0;
}
