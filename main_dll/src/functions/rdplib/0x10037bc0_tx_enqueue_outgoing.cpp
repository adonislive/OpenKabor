#include "rdplib.h"

static __inline msg_outgoing_t* txq_peek_head(txq_t* txq)
{
    return (msg_outgoing_t*)list_peek_head(&txq->list);
}

static __inline void txq_add_tail(txq_t* txq, msg_outgoing_t* outgoing)
{
    txq->queue_size += outgoing->size;
    list_add_tail(&txq->list, outgoing);
}

static __inline msg_outgoing_t* txq_remove_head(txq_t* txq)
{
    msg_outgoing_t* outgoing = (msg_outgoing_t*)list_remove_head(&txq->list);
    if (outgoing != 0) {
        txq->queue_size -= outgoing->size;
    }
    return outgoing;
}

static __inline int tx_outgoing_msg_in_outstanding_range(connection_t* c, msg_outgoing_t* outgoing)
{
    short delta = outgoing->msgid;
    delta -= c->tx_acked_thru;
    delta -= RDP_WINDOW;
    return delta < 0;
}

static __inline int tx_send_ready(connection_t* c)
{
    unsigned int queued = bandwidth_get_queue_size(&c->tx_bandwidth);
    unsigned int limit = c->tx_bandwidth.bandwidth >> 3;
    int ready = (queued < limit) ? 1 : 0;
    if (((sockaddr_com*)&c->tx_remote_addr)->scom_family == AF_COMPORT) {   // a serial line
        if (ready != 0 && rdp_serial_tx_ready(c->cn_rdp) != 0) {
            return 1;
        }
        return 0;
    }
    return ready;
}

static __inline void tx_send_virgin(connection_t* c, msg_outgoing_t* outgoing)
{
    unsigned int timesent = time_get_ms();
    outgoing->attempts += 1;
    outgoing->time_last_sent = timesent;
    outgoing->time_first_sent = timesent;
    tx_send_packet(c, (char*)(outgoing + 1), outgoing->size, outgoing->options);
    if ((outgoing->options & RDP_FLAG_MSGID) != 0) {
        g_rdp_stat->guaranteed_packets_tx += 1;   // 0x1005aacc
        g_rdp_stat->guaranteed_bytes_tx += outgoing->size;   // 0x1005aacc
        c->stat.guaranteed_packets_tx += 1;
        c->stat.guaranteed_bytes_tx += outgoing->size;
        txq_add_tail(&c->tx_outstanding_packets, outgoing);
    } else {
        g_rdp_stat->best_effort_packets_tx += 1;   // 0x1005aacc
        g_rdp_stat->best_effort_bytes_tx += outgoing->size;   // 0x1005aacc
        c->stat.best_effort_packets_tx += 1;
        c->stat.best_effort_bytes_tx += outgoing->size;
        fast_free(outgoing);
    }
}

// 0x10037bc0 tx_enqueue_outgoing (the Mac client's name) -- sends a message, or queues it: in tx_delayed_packets when it is RDP_WINDOW or more ahead of
// tx_acked_thru, in tx_virgin_packets when the line is busy or the first message isn't acknowledged. That first reliable one goes at once, with SYN
void __cdecl tx_enqueue_outgoing(connection_t* c, msg_outgoing_t* packet)
{
    unsigned short options = packet->options;

    if ((options & RDP_FLAG_MSGID) == 0 || c->tx_syn_sent != 0) {
        if ((options & RDP_FLAG_MSGID) == 0 || tx_outgoing_msg_in_outstanding_range(c, packet)) {
            if (c->tx_syn_acked != 0 && tx_send_ready(c)) {
                if (txq_peek_head(&c->tx_virgin_packets) != 0) {
                    txq_add_tail(&c->tx_virgin_packets, packet);
                    packet = txq_remove_head(&c->tx_virgin_packets);
                }
                tx_send_virgin(c, packet);
            } else {
                txq_add_tail(&c->tx_virgin_packets, packet);
            }
        } else {
            txq_add_tail(&c->tx_delayed_packets, packet);
        }
    } else {
        packet->options = (unsigned short)(options | RDP_FLAG_SYN);
        c->tx_syn_sent = 1;
        tx_send_virgin(c, packet);
    }
}

