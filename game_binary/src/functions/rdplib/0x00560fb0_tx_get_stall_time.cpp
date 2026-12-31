// 0x00560fb0 tx_get_stall_time
// Source shape: the outstanding queue is read through one pointer (txq), which txq_get_oldest_time_sent 0x00564740
// also takes.

// txq_get_oldest_time_sent 0x00564740 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)

#pragma optimize("t", on)
// 0x00560fb0
unsigned int __cdecl tx_get_stall_time(connection_t* connection)
{
    unsigned int currentLatency = 0;
    connection_t* c = connection;
    txq_t* txq = &c->tx_outstanding_packets;
    rdp_link_t* bufHead = txq->list.head;
    int sub_offset_8 = (bufHead != 0) ? (int)bufHead->item : 0;
    if (bufHead != 0 && sub_offset_8 != 0) {
        int lastPacketTime = txq_get_oldest_time_sent(txq);  // 0x00564740; the same pointer
        unsigned int currentTime = time_get_ms() /* 0x00562fe0 */;
        currentLatency = currentTime - lastPacketTime;
    }

    unsigned int threshold = (unsigned int)c->tx_rt_tracker.weighted_avg
                           + (unsigned int)c->tx_rt_tracker.std_deviation * 2;

    if (threshold <= 0x32) goto clamp_lo;
    if (threshold >= 0xFFFF) goto clamp_hi;
    if (0x32 < threshold) goto clamp_ok;
clamp_lo:
    threshold = 0x32;
    if (1) goto clamp_ok;
clamp_hi:
    threshold = 0xFFFF;
clamp_ok:
    threshold &= 0xFFFF;

    if (currentLatency > threshold) {
        return currentLatency - threshold;
    }
    return 0;
}
#pragma optimize("", on)
