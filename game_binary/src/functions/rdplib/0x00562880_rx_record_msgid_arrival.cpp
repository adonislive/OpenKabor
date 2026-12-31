#include "rdplib.h"   // rdplib declarations (real names, one header)
// bitarray_setbit 0x00564640 (rdplib.h)
// getbit 0x005646c0 (rdplib.h)
// bitarray_copy 0x00564580 (rdplib.h)

#pragma optimize("gty", on)
// 0x00562880
unsigned int __cdecl rx_record_msgid_arrival(connection_t* c, unsigned short seq) {
    int result = 0;
    unsigned short count;
    bitarray_t* bitarr;
    c->rx_time_last_msgid_arrival = time_get_ms();   // 0x00562fe0
    if ((short)c->rx_syn_recvd == (short)result) {
        c->rx_syn_recvd = 1;
        c->rx_syn_msgid = (short)seq;
        c->rx_received_all_thru = (short)(seq - 1);
        c->rx_highest_received = (short)(seq - 1);
    }
    short hi = (short)c->rx_msgid_count;
    if (hi == 0) {
        c->rx_msgid_hi = (short)seq;
        c->rx_msgid_lo = (short)seq;
    } else if (seq < c->rx_msgid_lo) {
        c->rx_msgid_lo = (short)seq;
    } else if (seq > c->rx_msgid_hi) {
        c->rx_msgid_hi = (short)seq;
    }
    hi++;
    c->rx_msgid_count = hi;
    short base = (short)c->rx_received_all_thru;
    if ((short)(base - seq) < 0) {
        if ((short)(seq - (short)c->rx_highest_received) > 0) {
            c->rx_highest_received = (short)seq;
        }
        bitarr = &c->rx_others_received;
        char more;
        if (bitarray_setbit(bitarr, (seq - (int)(unsigned short)base - 1) & 0xffff)) {   // 0x00564640
            result = 1;
            count = 0;
            more = getbit(bitarr->bits, count);   // 0x005646c0
        } else {
            count = 0;
            more = getbit(bitarr->bits, count);   // 0x005646c0
        }
        while (more) {
            count++;
            more = getbit(bitarr->bits, count);   // 0x005646c0
        }
        if (count > 0) {
            bitarray_copy(bitarr, bitarr->bits, count, 0x200);   // 0x00564580
            c->rx_received_all_thru += (short)count;
        }
    } else {
        result = 1;
    }
    return result;
}
