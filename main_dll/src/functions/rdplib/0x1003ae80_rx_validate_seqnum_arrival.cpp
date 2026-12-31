#include "rdplib.h"

// 0x1003ae80 rx_validate_seqnum_arrival (the Mac client's name) -- checks a packet's number. Returns 0 when it is new, 1 when it has come before or
// is more than 0x40 behind or 0x1000 ahead
unsigned int __cdecl rx_validate_seqnum_arrival(connection_t* c, unsigned short seqnum)
{
    int result = 0;
    short sequenceDifference = (short)(seqnum - c->rx_highest_seqnum_received);
    if (sequenceDifference <= 0 &&
        (sequenceDifference == 0 ||
         (sequenceDifference >= -0x40 && (((__int64)1 << (-1 - sequenceDifference)) & c->rx_recent_seqnum_history)))) {
        result = 1;
        g_rdp_stat->discarded_dup_seqnum++;   // 0x1005aacc
        c->stat.discarded_dup_seqnum++;
    } else if ((short)(sequenceDifference + 0x40) < 0 || (short)(sequenceDifference - 0x1000) > 0) {
        result = 1;
        g_rdp_stat->discarded_old_seqnum++;   // 0x1005aacc
        c->stat.discarded_old_seqnum++;
    }
    return result;
}
