#include "rdplib.h"

// 0x10038690 tx_abort_connection (the Mac client's name) -- drops the connection for an RDP_DISCONNECT_REASON_...: frees what was to be sent and what
// came in; a connection_close that waits gets 0. When an ICMP message came in the last 10 seconds, that is kept as the reason (not for
// PROTOCOL_ERROR); the counters go by the reason given
void __cdecl tx_abort_connection(connection_t* conn, unsigned int reason)
{
    txq_t* queue;
    msg_outgoing_t* message;

    queue = &conn->tx_delayed_packets;
    do {   // here and twice below: with the test in the head the bytes differ
        message = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (message != 0) {
            queue->queue_size -= message->size;
            fast_free(message);
        }
    } while (message != 0);

    queue = &conn->tx_virgin_packets;
    do {
        message = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (message != 0) {
            queue->queue_size -= message->size;
            fast_free(message);
        }
    } while (message != 0);

    queue = &conn->tx_outstanding_packets;
    do {
        message = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (message != 0) {
            queue->queue_size -= message->size;
            fast_free(message);
        }
    } while (message != 0);

    rx_flush_input_buffers(conn);

    if (conn->tx_syn_acked == 0) {
        g_rdp_stat->embryonic_connections_dropped++;   // 0x1005aacc
    }

    conn->tx_connected = 0;
    conn->tx_stopped = 1;
    conn->tx_disconnect_reason = reason;

    if (reason == RDP_DISCONNECT_REASON_PROTOCOL_ERROR) {
        g_rdp_stat->connections_dropped_hacker++;   // 0x1005aacc
    } else {
        if (conn->rx_icmp_received > 0) {
            unsigned int time_now = time_get_ms();
            if ((int)(time_now - conn->rx_icmp_time) < 10000) {
                conn->tx_disconnect_reason = RDP_DISCONNECT_REASON_ICMP;
            }
        }

        switch (reason) {
        case RDP_DISCONNECT_REASON_UNACKNOWLEDGED_MESSAGE:
            g_rdp_stat->connections_dropped_msg_age++;   // 0x1005aacc
            break;
        case RDP_DISCONNECT_REASON_PEER_RESET:
            g_rdp_stat->connections_dropped_rst++;   // 0x1005aacc
            break;
        case RDP_DISCONNECT_REASON_CONNECTION_INACTIVITY:
            g_rdp_stat->connections_dropped_no_response++;   // 0x1005aacc
            break;
        case RDP_DISCONNECT_REASON_ICMP:
            switch (conn->rx_icmp_type) {
            case 3:   // unreachable
                if (conn->rx_icmp_code < 0x10) {
                    g_rdp_stat->connections_dropped_unreachable[conn->rx_icmp_code]++;   // 0x1005aacc
                } else {
                    g_rdp_stat->connections_dropped_icmp_unknown++;   // 0x1005aacc
                }
                break;
            case 4:   // source quench
                g_rdp_stat->connections_dropped_source_quench++;   // 0x1005aacc
                break;
            case 0xb:   // the TTL has run out
                if (conn->rx_icmp_code < 2) {
                    g_rdp_stat->connections_dropped_ttl_expired[conn->rx_icmp_code]++;   // 0x1005aacc
                } else {
                    g_rdp_stat->connections_dropped_icmp_unknown++;   // 0x1005aacc
                }
                break;
            case 0xc:   // parameter problem
                if (conn->rx_icmp_code < 2) {
                    g_rdp_stat->connections_dropped_parameter_problem[conn->rx_icmp_code]++;   // 0x1005aacc
                } else {
                    g_rdp_stat->connections_dropped_icmp_unknown++;   // 0x1005aacc
                }
                break;
            }
            break;
        }
    }

    if (conn->tx_all_acked != 0) {
        *conn->tx_all_acked = 0;
        conn->tx_all_acked = 0;
    }
    if (conn->tx_all_acked_event != 0) {
        uevent_signal(conn->tx_all_acked_event);
        conn->tx_all_acked_event = 0;
    }
    conn->tx_enqueued_disconnect_msg = 0;
}
