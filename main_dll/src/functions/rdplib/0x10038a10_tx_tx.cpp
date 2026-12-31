#include "rdplib.h"

// 0x10038a10 tx_tx (the Mac client's name) -- sends one packet if the line is free within 10 ms: a new message, the oldest one again when its answer
// is overdue, or only an ack. Drops the connection when that message is older than tx_max_message_age, or than tx_max_service_outage with nothing
// heard for as long; before that, a connection with the TRACEROUTE bit starts a traceroute
void __cdecl tx_tx(connection_t* c)
{
    txq_t* virgin = &c->tx_virgin_packets;
    list_peek_head(&virgin->list);
    txq_t* outstanding = &c->tx_outstanding_packets;
    msg_outgoing_t* oldest = (msg_outgoing_t*)list_peek_head(&outstanding->list);
    unsigned int now = time_get_ms();
    int time_empty = bandwidth_get_time_empty(&c->tx_bandwidth);
    if (((sockaddr_com*)&c->tx_remote_addr)->scom_family == AF_COMPORT)       // a serial line
        time_empty = rdp_serial_get_time_empty(c->cn_rdp);

    g_rdp_stat->shipping_tx++;   // 0x1005aacc
    if ((int)((now - time_empty) + 10) >= 0) {
        if (c->tx_syn_acked != 0) {
            unsigned int age = 0;
            msg_outgoing_t* next = (msg_outgoing_t*)list_peek_head(&virgin->list);
            msg_outgoing_t* sent = (msg_outgoing_t*)list_peek_head(&outstanding->list);
            if (sent != 0)
                age = time_get_ms() - sent->time_last_sent;
            if (next != 0) {
                int send_new = 1;
                if (((sockaddr_com*)&c->tx_remote_addr)->scom_family == AF_COMPORT) {
                    if (age > 0x2710)   // 10 seconds
                        send_new = 0;
                } else {
                    unsigned int wait_ms, round_trip;
                    round_trip = c->tx_rt_tracker.weighted_avg + 3u * c->tx_rt_tracker.std_deviation;
                    // at least 50 ms
                    wait_ms = (round_trip > 0x32 ? round_trip : 0x32) < 0xffff ? (0x32 < round_trip ? round_trip : 0x32) : 0xffff;
                    if (age > (wait_ms & 0xffff))
                        send_new = 0;
                }
                if (send_new) {
                    msg_outgoing_t* message = (msg_outgoing_t*)list_remove_head(&virgin->list);
                    if (message != 0)
                        virgin->queue_size -= message->size;
                    unsigned int time_sent = time_get_ms();
                    int size = message->size;
                    message->attempts += 1;
                    message->time_last_sent = time_sent;
                    message->time_first_sent = time_sent;
                    tx_send_packet(c, (char*)(message + 1), size, message->options);        // the data follows the msg_outgoing_t

                    if ((message->options & RDP_FLAG_MSGID) != 0) {
                        g_rdp_stat->guaranteed_packets_tx++;   // 0x1005aacc
                        g_rdp_stat->guaranteed_bytes_tx += message->size;   // 0x1005aacc
                        c->stat.guaranteed_packets_tx++;
                        c->stat.guaranteed_bytes_tx += message->size;
                        outstanding->queue_size += message->size;
                        list_add_tail(&outstanding->list, message);
                        return;
                    }
                    g_rdp_stat->best_effort_packets_tx++;   // 0x1005aacc
                    g_rdp_stat->best_effort_bytes_tx += message->size;   // 0x1005aacc
                    c->stat.best_effort_packets_tx++;
                    c->stat.best_effort_bytes_tx += message->size;
                    fast_free(message);
                    return;
                }
            }
        }

        if (oldest != 0) {
            unsigned int wait_ms, round_trip;
            round_trip = c->tx_rt_tracker.weighted_avg + 2u * c->tx_rt_tracker.std_deviation;
            // at least 50 ms
            wait_ms = (round_trip > 0x32 ? round_trip : 0x32) < 0xffff ? (0x32 < round_trip ? round_trip : 0x32) : 0xffff;
            unsigned short resend_wait = (unsigned short)wait_ms;
            if ((int)(oldest->time_last_sent + resend_wait - now - 10) <= 0) {
                unsigned int quiet = now - c->rx_time_last_arrival;
                unsigned int waiting = now - oldest->time_first_sent;
                if ((waiting >= c->tx_max_message_age >> 1 ||
                     (waiting >= c->tx_max_service_outage >> 1 && quiet >= c->tx_max_service_outage)) &&
                    (c->cn_flags & RDP_CONNECTION_FEATURE_TRACEROUTE) != 0)
                    trace_start(c);
                if (waiting < c->tx_max_message_age &&
                    (waiting < c->tx_max_service_outage ||
                     quiet < c->tx_max_service_outage)) {
                    msg_outgoing_t* resent = (msg_outgoing_t*)list_remove_head(&outstanding->list);
                    if (resent != 0)
                        outstanding->queue_size -= resent->size;
                    resent->attempts += 1;
                    resent->time_last_sent = now;
                    if ((short)((resent->msgid - c->tx_acked_thru) - RDP_WINDOW) < 0) {      // inside the window
                        tx_send_packet(c, (char*)(resent + 1), resent->size, resent->options);
                        g_rdp_stat->guaranteed_packets_retx++;   // 0x1005aacc
                        g_rdp_stat->guaranteed_bytes_retx += resent->size;   // 0x1005aacc
                        c->stat.guaranteed_packets_retx++;
                        c->stat.guaranteed_bytes_retx += resent->size;
                    }
                    outstanding->queue_size += resent->size;
                    list_add_tail(&outstanding->list, resent);
                    return;
                }
                if (c->tx_connected == 0)
                    return;
                if (waiting >= c->tx_max_message_age) {
                    tx_abort_connection(c, RDP_DISCONNECT_REASON_UNACKNOWLEDGED_MESSAGE);
                    return;
                }
                tx_abort_connection(c, RDP_DISCONNECT_REASON_CONNECTION_INACTIVITY);
                return;
            }
        }

        if (c->tx_delayed_ack != 0) {
            tx_send_packet(c, 0, 0, 0);
            return;
        }
        g_rdp_stat->shipping_tx_useless++;   // 0x1005aacc
    } else {
        g_rdp_stat->shipping_tx_not_ready++;   // 0x1005aacc
    }
}
