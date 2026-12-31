// COMPILE_FLAGS: /Og /Oy
// 0x005603b0 tx_abort_connection
// Source shape: every switch arm does its own `(*cp)++`. The original has one shared increment block (0x005605be);
// the identical copies give `zero` more uses, so it is colored first and takes EDI, as in the original (list ESI,
// conn EBX), and c2 merges the copies back into that one block.

#include "rdplib.h"   // rdplib declarations (real names, one header)
// list_remove_head 0x00561e10 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// rx_flush_input_buffers 0x00562250 (rdplib.h)
// uevent_signal 0x005641a0 (rdplib.h)

// 0x005603b0
void __cdecl tx_abort_connection(connection_t* conn, unsigned int disconnectReason)
{
    unsigned int list;   // a txq_t* in the loops, then the disconnect reason
    int node;

    unsigned int zero;
    unsigned __int64* cp;
    connection_t* c = conn;

    list = (unsigned int)&c->tx_delayed_packets;
    zero = 0;
    while (1) {
        node = (int)list_remove_head((list_t*)(list));   // 0x00561e10
        if (node == (int)zero) break;
        ((txq_t*)list)->queue_size -= ((msg_outgoing_t*)node)->size;
        fast_free((void*)(node));
    }

    zero = (unsigned int)node;

    list = (unsigned int)&c->tx_virgin_packets;
    while (1) {
        node = (int)list_remove_head((list_t*)(list));   // 0x00561e10
        if (node == (int)zero) break;
        ((txq_t*)list)->queue_size -= ((msg_outgoing_t*)node)->size;
        fast_free((void*)(node));
    }

    list = (unsigned int)&c->tx_outstanding_packets;
    while (1) {
        node = (int)list_remove_head((list_t*)(list));   // 0x00561e10
        if (node == (int)zero) break;
        ((txq_t*)list)->queue_size -= ((msg_outgoing_t*)node)->size;
        fast_free((void*)(node));
    }

    rx_flush_input_buffers(conn);   // 0x00562250

    if (c->tx_syn_acked == zero) {
        rdp_stat* stats = g_rdp_stat;
        unsigned __int64* cnt = &stats->embryonic_connections_dropped;
        (*cnt)++;
    }

    c->tx_connected = zero;
    c->tx_stopped = 1;
    list = disconnectReason;
    c->tx_disconnect_reason = list;

    if (list == 0x60000) {
        cp = &g_rdp_stat->connections_dropped_hacker;
        (*cp)++;
        goto cleanup;
    }

    if (c->rx_icmp_received > zero) {
        unsigned int time_now = ((int)time_get_ms() /* 0x00562fe0 */);
        if ((int)(time_now - c->rx_icmp_time) < 10000) {
            c->tx_disconnect_reason = 0x30000;
        }
    }

    switch (list) {
    case 0x40000:
        cp = &g_rdp_stat->connections_dropped_msg_age;
        (*cp)++;
        goto cleanup;
    case 0x10000:
        cp = &g_rdp_stat->connections_dropped_rst;
        (*cp)++;
        goto cleanup;
    case 0x50000:
        cp = &g_rdp_stat->connections_dropped_no_response;
        (*cp)++;
        goto cleanup;
    case 0x30000:
        {
            unsigned int opcode = (unsigned int)c->rx_icmp_type;
            switch (opcode) {
            case 3:
                if (c->rx_icmp_code < 0x10) {
                    cp = &g_rdp_stat->connections_dropped_unreachable[(unsigned int)c->rx_icmp_code];
                    (*cp)++;
                    goto cleanup;
                }
                cp = &g_rdp_stat->connections_dropped_icmp_unknown;
                (*cp)++;
                goto cleanup;
            case 4:
                cp = &g_rdp_stat->connections_dropped_source_quench;
                (*cp)++;
                goto cleanup;
            case 0xb:
                if (c->rx_icmp_code < 2) goto b250;
                cp = &g_rdp_stat->connections_dropped_icmp_unknown;
                (*cp)++;
                goto cleanup;
b250:
                cp = &g_rdp_stat->connections_dropped_ttl_expired[(unsigned int)c->rx_icmp_code];
                (*cp)++;
                goto cleanup;
            case 0xc:
                if (c->rx_icmp_code < 2) {
                    cp = &g_rdp_stat->connections_dropped_parameter_problem[(unsigned int)c->rx_icmp_code];
                    (*cp)++;
                    goto cleanup;
                }
                cp = &g_rdp_stat->connections_dropped_icmp_unknown;
                (*cp)++;
                goto cleanup;
            }
            goto cleanup;
        }
    }

cleanup:
    {
        unsigned int* result_ptr = c->tx_all_acked;
        if (result_ptr != 0) {
            *result_ptr = zero;
            c->tx_all_acked = (unsigned int*)zero;
        }
        int event_handle = (int)c->tx_all_acked_event;
        if (event_handle != 0) {
            uevent_signal((uevent_t*)(event_handle));   // 0x005641a0
            c->tx_all_acked_event = (uevent_t*)zero;
        }
        c->tx_enqueued_disconnect_msg = zero;
    }
}
