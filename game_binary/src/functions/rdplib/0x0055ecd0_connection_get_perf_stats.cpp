
// 0x0055ecd0 connection_get_perf_stats
// __cdecl, 2 args (connection, perfStatsOut)
// 3 callee-saves: EBX, ESI, EDI
// 4 calls all __cdecl

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)

// connhash_lock 0x00561ab0 (rdplib.h)
// tx_get_stall_time 0x00560fb0 (rdplib.h)
// rdp_unlock 0x0055bb30 (rdplib.h)
// rdp_get_serial_stall_time 0x0055e0d0 (rdplib.h)

// 0x0055ecd0
void __cdecl connection_get_perf_stats(connection_t* c, perf_stats_t* out)
{
    connhash_lock(&c->cn_rdp->addr_map, (void*)&c->tx_remote_addr);   // 0x00561ab0
    out->time_last_arrival = c->rx_time_last_arrival;
    out->recent_seqnum_history = c->rx_recent_seqnum_history;
    out->highest_seqnum_received = c->rx_highest_seqnum_received;
    out->average_rt_time = c->tx_rt_tracker.weighted_avg;
    out->std_deviation = c->tx_rt_tracker.std_deviation;
    out->last_rt_time = c->tx_last_rt_time;
    out->queue_size = c->tx_delayed_packets.queue_size + c->tx_virgin_packets.queue_size + c->tx_outstanding_packets.queue_size;
    out->stall_time = tx_get_stall_time(c);   // 0x00560fb0
    rdp_unlock(c);   // 0x0055bb30
    if (((sockaddr_com*)&c->tx_remote_addr)->scom_family == 0x45) {   // a serial address
        out->stall_time = rdp_get_serial_stall_time(c->cn_rdp);   // 0x0055e0d0
    }
}
