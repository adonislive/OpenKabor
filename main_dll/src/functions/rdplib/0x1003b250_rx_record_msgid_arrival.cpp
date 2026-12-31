#include "rdplib.h"

// 0x1003b250 rx_record_msgid_arrival (the Mac client's name) -- notes that a reliable message has come, and moves rx_received_all_thru on up to the
// next one that is missing. The first message of all sets where the numbers start. Returns 1 when this one has come before, otherwise 0
unsigned int __cdecl rx_record_msgid_arrival(connection_t* c, unsigned short msgid)
{
    int result = 0;
    unsigned short count;
    bitarray_t* mask;
    c->rx_time_last_msgid_arrival = time_get_ms();
    if (c->rx_syn_recvd == result) {
        c->rx_syn_recvd = 1;
        c->rx_syn_msgid = msgid;
        c->rx_received_all_thru = (short)(msgid - 1);
        c->rx_highest_received = (short)(msgid - 1);
    }
    short newCount = c->rx_msgid_count;
    if (newCount == 0) {
        c->rx_msgid_hi = msgid;
        c->rx_msgid_lo = msgid;
    } else if (msgid < c->rx_msgid_lo) {
        c->rx_msgid_lo = msgid;
    } else if (msgid > c->rx_msgid_hi) {
        c->rx_msgid_hi = msgid;
    }
    newCount++;
    c->rx_msgid_count = newCount;
    short base = c->rx_received_all_thru;
    if ((short)(base - msgid) < 0) {
        if ((short)(msgid - c->rx_highest_received) > 0) {
            c->rx_highest_received = msgid;
        }
        mask = &c->rx_others_received;
        char more;
        if (bitarray_setbit(mask, (msgid - base - 1) & 0xffff)) {
            result = 1;
            count = 0;
            more = getbit(mask->bits, count);
        } else {
            count = 0;
            more = getbit(mask->bits, count);
        }
        while (more) {
            count++;
            more = getbit(mask->bits, count);
        }
        if (count > 0) {
            bitarray_copy(mask, mask->bits, count, sizeof(mask->bits));
            c->rx_received_all_thru += count;
        }
    } else {
        result = 1;
    }
    return result;
}
