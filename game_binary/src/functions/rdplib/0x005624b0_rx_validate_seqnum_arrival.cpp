
// 0x005624b0 rx_validate_seqnum_arrival
// Source shape: the merge point, result=0|1 at done, forces callee-saved register (EBX=zero cache under /Ot)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("", on)
#pragma optimize("gty", on)
// 0x005624b0
unsigned int __cdecl rx_validate_seqnum_arrival(connection_t* c, unsigned short packetSequenceNumber)
{
    int result = 0;
    short sequenceDifference = (short)(packetSequenceNumber - c->rx_highest_seqnum_received);

    if (sequenceDifference > 0) {
        goto range_check;
    }
    if (sequenceDifference == 0) {
        goto duplicate;
    }
    if (sequenceDifference < (short)-0x40) {
        goto range_check;
    }

    {
        __int64 bitMask = (__int64)1 << (-1 - (int)sequenceDifference);
        if (bitMask & c->rx_recent_seqnum_history) {
            goto duplicate;
        }
    }

range_check:
    if ((short)(sequenceDifference + 0x40) < 0) {
        goto out_of_range;
    }
    if ((short)(sequenceDifference - 0x1000) <= 0) {
        goto done;
    }

out_of_range:
    {
        result = 1;
        g_rdp_stat->discarded_old_seqnum++;
        c->stat.discarded_old_seqnum++;
        goto done;
    }

duplicate:
    {
        result = 1;
        g_rdp_stat->discarded_dup_seqnum++;
        c->stat.discarded_dup_seqnum++;
    }

done:
    return result;
}
#pragma optimize("s", on)
