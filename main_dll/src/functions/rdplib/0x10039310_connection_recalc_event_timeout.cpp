#include "rdplib.h"

// 0x10039310 connection_recalc_event_timeout (the Mac client's name) -- what the connection has to do next (cn_event_type) and when (due), whichever
// comes first: tx_tx, a tx_send_alive 10 seconds after the last reliable message, a trace_send, or its removal when it is closed
void __cdecl connection_recalc_event_timeout(connection_t* c, timeout_data* due)
{
    due->infinite = 1;
    due->time = 0;
    c->cn_event_type = CONNECTION_EVENT_NONE;

    if (c->tx_connected != 0 && c->tx_stopped == 0) {
        tx_get_event_time(c, due);
        if (due->infinite == 0)
            c->cn_event_type = CONNECTION_EVENT_TX;
    } else if (c->tx_connected != 0 && c->tx_stopped != 0 && c->tx_delayed_ack != 0) {
        c->cn_event_type = CONNECTION_EVENT_TX;
        due->infinite = 0;
        due->time = c->tx_ack_time;
    }

    if ((c->cn_flags & RDP_CONNECTION_FEATURE_KEEPALIVE) && c->tx_syn_sent != 0 && c->tx_fin_sent == 0 && c->tx_connected != 0 && c->tx_stopped == 0) {
        int alive_time = c->tx_time_last_guaranteed_send + 0x2710;   // 10 seconds
        if (due->infinite != 0 || (int)(alive_time - due->time) < 0) {
            c->cn_event_type = CONNECTION_EVENT_ALIVE;
            due->infinite = 0;
            due->time = alive_time;
        }
    }

    if ((c->cn_flags & RDP_CONNECTION_FEATURE_TRACEROUTE) && c->trace_pass < 3) {
        int trace_time;
        if (c->trace_en_route != 0) {
            unsigned int round_trip = c->tx_rt_tracker.weighted_avg + c->tx_rt_tracker.std_deviation * 2;
            // at least 50 ms
            unsigned int wait_time = ((round_trip > 0x32 ? round_trip : 0x32) < 0xffff)
                                 ? (0x32 < round_trip ? round_trip : 0x32)
                                 : 0xffff;
            trace_time = c->trace_time + (unsigned short)wait_time;
        } else {
            trace_time = c->trace_time;
        }
        if (due->infinite != 0 || (int)(trace_time - due->time) < 0) {
            c->cn_event_type = CONNECTION_EVENT_TRACE;
            due->infinite = 0;
            due->time = trace_time;
        }
    }

    if (c->cn_closed != 0) {
        if (due->infinite != 0 || (int)(c->cn_delete_time - due->time) < 0) {
            c->cn_event_type = CONNECTION_EVENT_DELETE;
            due->infinite = 0;
            due->time = c->cn_delete_time;
        }
    }
}
