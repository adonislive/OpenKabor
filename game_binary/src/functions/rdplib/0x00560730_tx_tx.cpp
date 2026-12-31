// COMPILE_FLAGS: /Og /Oy
// 0x00560730 tx_tx

#include "rdplib.h"   // rdplib declarations (real names, one header)

// bandwidth_get_time_empty 0x00564540 (rdplib.h)
// rdp_serial_get_time_empty 0x0055e0b0 (rdplib.h)
// list_remove_head 0x00561e10 (rdplib.h)
// tx_send_packet 0x00560b70 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// trace_start 0x00560dd0 (rdplib.h)
// tx_abort_connection 0x005603b0 (rdplib.h)

#pragma optimize("gty", on)
// 0x00560730
void __cdecl tx_tx(connection_t* connectionHandle)
{
    int zero = 0;
    int connectionPtr = (int)connectionHandle;
    connection_t* c = (connection_t*)connectionPtr;
    txq_t* outstanding = &connectionHandle->tx_outstanding_packets;
    int headNode;   // the oldest outstanding message (msg_outgoing_t)
    if (connectionHandle->tx_outstanding_packets.list.head != 0)
        headNode = (int)connectionHandle->tx_outstanding_packets.list.head->item;
    else
        headNode = 0;

    unsigned int currentTime = time_get_ms() /* 0x00562fe0 */;
    int lastProcessTime = bandwidth_get_time_empty(&c->tx_bandwidth);   // 0x00564540
    if (((sockaddr_com*)&c->tx_remote_addr)->scom_family == 0x45)   // a serial address
        lastProcessTime = rdp_serial_get_time_empty(c->cn_rdp);   // 0x0055e0b0

    g_rdp_stat->shipping_tx++;
    if ((int)((currentTime - lastProcessTime) + 10) >= 0) {

    if (c->tx_syn_acked != 0) {
        txq_t* virgin = &c->tx_virgin_packets;
        int node;
        unsigned int timeoutValue = 0;
        if (virgin->list.head != 0)
            node = (int)virgin->list.head->item;
        else
            node = 0;
        if (outstanding->list.head != 0) {
            int packetData = (int)outstanding->list.head->item;
            if (packetData != 0)
                timeoutValue = time_get_ms() /* 0x00562fe0 */ - ((msg_outgoing_t*)packetData)->time_last_sent;
        }
        if (node != 0) {
            if (((sockaddr_com*)&c->tx_remote_addr)->scom_family == 0x45) {
                if (timeoutValue <= 0x2710) goto LAB_send_virgin;
            } else {
                unsigned int v;
                if (c->tx_rt_tracker.weighted_avg + 3u * (unsigned int)c->tx_rt_tracker.std_deviation <= 0x32) goto clamp_lo_a;
                if (c->tx_rt_tracker.weighted_avg + 3u * (unsigned int)c->tx_rt_tracker.std_deviation >= 0xffff) goto clamp_hi_a;
                v = c->tx_rt_tracker.weighted_avg + 3u * (unsigned int)c->tx_rt_tracker.std_deviation;
                if (0x32 < v) goto clamp_ok_a;
            clamp_lo_a:
                v = 0x32;
                if (1) goto clamp_ok_a;
            clamp_hi_a:
                v = 0xffff;
            clamp_ok_a:
                if (timeoutValue <= (v & 0xffff)) {
LAB_send_virgin:
                    int item = (int)list_remove_head((list_t*)virgin);   // 0x00561e10
                    if (item != 0)
                        virgin->queue_size -= ((msg_outgoing_t*)item)->size;
                    msg_outgoing_t* o = (msg_outgoing_t*)item;
                    unsigned int t = time_get_ms() /* 0x00562fe0 */;
                    int sz = o->size;
                    o->attempts += 1;
                    o->time_last_sent = t;
                    o->time_first_sent = t;
                    tx_send_packet((connection_t*)connectionPtr, (char*)(o + 1), sz, (o->options));   // 0x00560b70; the data follows the msg_outgoing_t

                    if ((o->options & 0x200) != 0) {
                        g_rdp_stat->guaranteed_packets_tx++;
                        g_rdp_stat->guaranteed_bytes_tx += o->size;
                        c->stat.guaranteed_packets_tx++;
                        c->stat.guaranteed_bytes_tx += o->size;
                        outstanding->queue_size += o->size;
                        list_add_tail((list_t*)outstanding, (rdp_link_t*)(item));   // 0x00561dd0
                        return;
                    }
                    g_rdp_stat->best_effort_packets_tx++;
                    g_rdp_stat->best_effort_bytes_tx += o->size;
                    c->stat.best_effort_packets_tx++;
                    c->stat.best_effort_bytes_tx += o->size;
                    fast_free((void*)item);
                    return;
                }
            }
        }
    }

LAB_803:
    if (headNode != 0) {
        unsigned int v;
        if (c->tx_rt_tracker.weighted_avg + 2u * (unsigned int)c->tx_rt_tracker.std_deviation <= 0x32) goto clamp_lo_b;
        if (c->tx_rt_tracker.weighted_avg + 2u * (unsigned int)c->tx_rt_tracker.std_deviation >= 0xffff) goto clamp_hi_b;
        v = c->tx_rt_tracker.weighted_avg + 2u * (unsigned int)c->tx_rt_tracker.std_deviation;
        if (0x32 < v) goto clamp_ok_b;
    clamp_lo_b:
        v = 0x32;
        if (1) goto clamp_ok_b;
    clamp_hi_b:
        v = 0xffff;
    clamp_ok_b:
        unsigned short vt = (unsigned short)v;
        if ((int)(((msg_outgoing_t*)headNode)->time_last_sent + (int)vt - (int)currentTime - 10) <= 0) {
        unsigned int retryInterval = currentTime - c->rx_time_last_arrival;
        unsigned int timeSinceLastPacket = currentTime - ((msg_outgoing_t*)headNode)->time_first_sent;
        if (timeSinceLastPacket < c->tx_max_message_age >> 1) {
            unsigned int half = c->tx_max_service_outage >> 1;
            if (timeSinceLastPacket < half || retryInterval < c->tx_max_service_outage)
                goto LAB_eb;
        }
        if (((unsigned char)c->cn_flags & 2) != 0)   // traceroute
            trace_start((connection_t*)connectionPtr);   // 0x00560dd0
LAB_eb:
        if (timeSinceLastPacket < c->tx_max_message_age &&
            (timeSinceLastPacket < c->tx_max_service_outage ||
             retryInterval < c->tx_max_service_outage)) {
            headNode = (int)list_remove_head((list_t*)outstanding);   // 0x00561e10
            if (headNode != 0)
                outstanding->queue_size -= ((msg_outgoing_t*)headNode)->size;
            msg_outgoing_t* h = (msg_outgoing_t*)headNode;
            h->attempts += 1;
            h->time_last_sent = currentTime;
            if ((short)(((short)h->msgid - (short)c->tx_acked_thru) - 0x78) < 0) {   // inside the window
                tx_send_packet((connection_t*)connectionPtr, (char*)(h + 1), h->size, (h->options));   // 0x00560b70
                g_rdp_stat->guaranteed_packets_retx++;
                g_rdp_stat->guaranteed_bytes_retx += h->size;
                c->stat.guaranteed_packets_retx++;
                c->stat.guaranteed_bytes_retx += h->size;
            }
            outstanding->queue_size += h->size;
            list_add_tail((list_t*)outstanding, (rdp_link_t*)(headNode));   // 0x00561dd0
            return;
        }
        if (c->tx_connected == 0)
            return;
        if (timeSinceLastPacket >= c->tx_max_message_age) {
            tx_abort_connection((connection_t*)connectionPtr, 0x40000);   // 0x005603b0
            return;
        }
        tx_abort_connection((connection_t*)connectionPtr, 0x50000);   // 0x005603b0
        return;
        }
    }

    if (c->tx_delayed_ack != 0) {
        tx_send_packet((connection_t*)connectionPtr, (char*)(0), 0, (0));   // 0x00560b70
        return;
    }
    g_rdp_stat->shipping_tx_useless++;
    return;

    }

    g_rdp_stat->shipping_tx_not_ready++;
    return;
}
