// COMPILE_FLAGS: /Og /Oy
// 0x0055f0e0 tx_handle_ack

#include "rdplib.h"   // rdplib declarations (real names, one header)
// txq_remove_msgid 0x005646e0 (rdplib.h)
// timeout_add_sample 0x00564290 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// uevent_signal 0x005641a0 (rdplib.h)

// 0x0055f0e0
void __cdecl tx_handle_ack(connection_t* c, unsigned short sequence_number)
{
    int packet_entry = ((int)txq_remove_msgid(&c->tx_outstanding_packets, (sequence_number)));   // 0x005646e0

    rdp_stat* stats = g_rdp_stat;
    int zero = 0;
    unsigned __int64* cnt = &stats->messages_acked;
    (*cnt)++;

    c->stat.messages_acked++;

    if (packet_entry != zero) {
        msg_outgoing_t* msg = (msg_outgoing_t*)packet_entry;
        unsigned int rtt = ((int)time_get_ms() /* 0x00562fe0 */);
        stats = g_rdp_stat;
        rtt -= msg->time_first_sent;
        cnt = &stats->packets_updated_rtt_attempts;
        (*cnt)++;

        c->stat.packets_updated_rtt_attempts++;

        if ((short)msg->attempts == 1) {
            stats = g_rdp_stat;
            cnt = &stats->packets_updated_rtt;
            (*cnt)++;

            c->stat.packets_updated_rtt++;

            timeout_add_sample(&c->tx_rt_tracker, rtt, ((short)msg->attempts));   // 0x00564290

            c->tx_last_rt_time = (unsigned short)rtt;
        }

        fast_free((void*)(packet_entry));
    }

    if (c->tx_syn_sent != zero && c->tx_syn_acked == zero) {
        c->tx_syn_acked = 1;

        stats = g_rdp_stat;
        cnt = &stats->connections_established;
        (*cnt)++;

        c->tx_max_message_age = 0x1d4c0;
        c->tx_max_service_outage = 0x7530;
    }

    if (c->tx_fin_sent != zero) {
        if (c->tx_fin_acked == zero && (short)sequence_number == (short)c->tx_fin_msgid) {
            c->tx_fin_acked = 1;
        }
    }
    if (c->tx_fin_sent != zero &&
        (short)c->tx_acked_thru == (short)c->tx_fin_msgid) {
        unsigned int* result_ptr = c->tx_all_acked;
        if (result_ptr != (unsigned int*)zero) {
            *result_ptr = 1;
            c->tx_all_acked = (unsigned int*)zero;
        }
        int event_handle = (int)c->tx_all_acked_event;
        if (event_handle != zero) {
            uevent_signal((uevent_t*)(event_handle));   // 0x005641a0
            c->tx_all_acked_event = (uevent_t*)zero;
        }
    }
}
