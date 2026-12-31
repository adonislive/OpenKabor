#include "rdplib.h"

// 0x100373b0 tx_handle_ack (the Mac client's name) -- the other side has this message: frees it and, when it was sent only once, takes its round trip
// into the average. The first one makes the connection established: from then on 120 seconds for a message and 30 for any packet. Mistake of the DLL:
// the last test never holds, because tx_acked_thru is moved after this call; connection_close isn't told here that all has arrived
void __cdecl tx_handle_ack(connection_t* c, unsigned short sequence_number)
{
    msg_outgoing_t* msg = txq_remove_msgid(&c->tx_outstanding_packets, sequence_number);

    g_rdp_stat->messages_acked++;   // 0x1005aacc
    c->stat.messages_acked++;

    if (msg != 0) {
        unsigned int rtt = time_get_ms();
        rtt -= msg->time_first_sent;
        g_rdp_stat->packets_updated_rtt_attempts++;   // 0x1005aacc
        c->stat.packets_updated_rtt_attempts++;

        if (msg->attempts == 1) {
            g_rdp_stat->packets_updated_rtt++;   // 0x1005aacc
            c->stat.packets_updated_rtt++;

            timeout_add_sample(&c->tx_rt_tracker, rtt, msg->attempts);

            c->tx_last_rt_time = (unsigned short)rtt;
        }

        fast_free(msg);
    }

    if (c->tx_syn_sent != 0 && c->tx_syn_acked == 0) {
        c->tx_syn_acked = 1;

        g_rdp_stat->connections_established++;   // 0x1005aacc

        c->tx_max_message_age = 0x1d4c0;      // 120 seconds
        c->tx_max_service_outage = 0x7530;    // 30 seconds
    }

    if (c->tx_fin_sent != 0) {
        if (c->tx_fin_acked == 0 && sequence_number == c->tx_fin_msgid) {
            c->tx_fin_acked = 1;
        }
    }
    if (c->tx_fin_sent != 0 &&
        c->tx_acked_thru == c->tx_fin_msgid) {
        unsigned int* acked = c->tx_all_acked;
        if (acked != 0) {
            *acked = 1;
            c->tx_all_acked = 0;
        }
        uevent_t* acked_event = c->tx_all_acked_event;
        if (acked_event != 0) {
            uevent_signal(acked_event);
            c->tx_all_acked_event = 0;
        }
    }
}