// 0x0055e1a0 connection_recalc_event_timeout
// COMPILE_FLAGS: /O2

// tx_get_event_time 0x005602b0 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)

// 0x0055e1a0
void connection_recalc_event_timeout(connection_t* c, timeout_data* t) {
    int value, other;
    t->infinite = 1;
    t->time = 0;
    value = c->tx_connected;
    c->cn_event_type = 0;

    if (value != 0) {
        other = c->tx_stopped;
        if (other == 0) {
            tx_get_event_time(c, t);   // 0x005602b0
            value = t->infinite;
            if (value == 0) {
                c->cn_event_type = 2;   // tx
            }
            goto section2;
        }
    }
    // else_path: OUTSIDE the if scope -- memory rereads force checks
    if (c->tx_connected == 0) goto section2;
    if (c->tx_stopped == 0) goto section2;
    if (c->tx_delayed_ack == 0) goto section2;
    c->cn_event_type = 2;   // tx
    t->infinite = 0;
    value = c->tx_ack_time;
    t->time = value;

section2:
    {
        unsigned char flags = (unsigned char)c->cn_flags;
        other = 3;
        if (!(flags & 1)) goto section3;   // keepalive
        value = c->tx_syn_sent;
        if (value == 0) goto section3;
        value = c->tx_fin_sent;
        if (value != 0) goto section3;
        value = c->tx_connected;
        if (value == 0) goto section3;
        value = c->tx_stopped;
        if (value != 0) goto section3;
        value = c->tx_time_last_guaranteed_send;
        {
            int delta = t->infinite;
            value += 0x2710;
            if (delta != 0) goto set3;
            delta = value;
            delta -= t->time;
            if (delta >= 0) goto section3;
        }
    set3:
        c->cn_event_type = other;   // 3, alive
        t->infinite = 0;
        t->time = value;
    }

section3:
    if (!((unsigned char)c->cn_flags & 2)) goto section4;   // traceroute
    if (c->trace_pass >= (unsigned int)other) goto section4;
    value = c->trace_en_route;
    if (value != 0) {
        value = 0;
        other = 0;
        value = c->tx_rt_tracker.std_deviation;
        other = c->tx_rt_tracker.weighted_avg;
        other = other + value * 2;
        {
            unsigned int t2 = (unsigned int)other;
            unsigned int v = ((t2 > 0x32 ? t2 : 0x32) < 0xffff)
                                 ? (0x32 < t2 ? t2 : 0x32)
                                 : 0xffff;
            value = c->trace_time + (int)(unsigned short)v;
        }
        goto timeout_done;
    }
    value = c->trace_time;

timeout_done:
    if (t->infinite != 0) goto set4;
    { other = t->time; int delta = value; delta -= other; if (delta >= 0) goto section4; }
set4:
    c->cn_event_type = 4;   // trace
    t->infinite = 0;
    t->time = value;

section4:
    value = c->cn_closed;
    if (value == 0) return;
    if (t->infinite != 0) goto set1;
    value = c->cn_delete_time;
    other = t->time;
    value -= other;
    if (value >= 0) return;
set1:
    c->cn_event_type = 1;   // delete
    t->infinite = 0;
    other = c->cn_delete_time;
    t->time = other;
}
