// 0x0055f8f0 tx_enqueue_outgoing, written as rdplib writes it:
// check_rdp/rdp-main/rdplib/src/tx.c:744 tx_enqueue_outgoing + tx.c:648 tx_send_virgin
// + txq.h's static txq_add_tail / txq_peek_head / txq_remove_head.
// Source shape: the send body and the queue ops are __inline HELPERS that
// c2 expands and cross-jumps itself, instead of two hand-written textual copies joined by a
// goto chain. This is not a layout edit -- it is
// an IR-construction edit: compiler-inlined clones get their own web/local numbering.
#include "rdplib.h"   // rdplib declarations (real names, one header)

// tx_send_packet 0x00560b70 (rdplib.h)
// bandwidth_get_queue_size 0x005644c0 (rdplib.h)
// rdp_serial_tx_ready 0x0055e090 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)
// list_remove_head 0x00561e10 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)

#pragma optimize("gt", on)

static __inline int* list_peek_head(int* list)
{
    rdp_link_t* head = ((list_t*)list)->head;
    if (head == 0) {
        return 0;
    }
    return (int*)head->item;
}

static __inline void txq_add_tail(int* txq, int* outgoing)
{
    ((txq_t*)txq)->queue_size += ((msg_outgoing_t*)outgoing)->size;
    list_add_tail((list_t*)txq, (rdp_link_t*)outgoing);   // 0x00561dd0
}

static __inline int* txq_remove_head(int* txq)
{
    int* outgoing = ((int*)list_remove_head((list_t*)txq));   // 0x00561e10
    if (outgoing != 0) {
        ((txq_t*)txq)->queue_size -= ((msg_outgoing_t*)outgoing)->size;
    }
    return outgoing;
}

static __inline int tx_outgoing_msg_in_outstanding_range(int c, int* outgoing)
{
    short delta = (short)(((msg_outgoing_t*)outgoing)->msgid);
    delta -= (short)((connection_t*)c)->tx_acked_thru;
    delta -= 0x78;   // the window: 0x78 msgids
    return delta < 0;
}

static __inline int tx_send_ready(int c)
{
    connection_t* cn = (connection_t*)c;
    unsigned int tokens = bandwidth_get_queue_size(&cn->tx_bandwidth);   // 0x005644c0
    unsigned int cap = cn->tx_bandwidth.bandwidth >> 3;
    int ready = (tokens < cap) ? 1 : 0;
    if ((unsigned short)((sockaddr_com*)&cn->tx_remote_addr)->scom_family == 0x45) {   // a serial address
        if (ready != 0 && rdp_serial_tx_ready(cn->cn_rdp) != 0) {   // 0x0055e090
            return 1;
        }
        return 0;
    }
    return ready;
}

static __inline void tx_send_virgin(int c, int* outgoing)
{
    connection_t* cn = (connection_t*)c;
    msg_outgoing_t* o = (msg_outgoing_t*)outgoing;
    unsigned int timesent = time_get_ms() /* 0x00562fe0 */;
    o->attempts += 1;
    o->time_last_sent = timesent;
    o->time_first_sent = timesent;
    tx_send_packet((connection_t*)c, (char*)(o + 1), o->size, (o->options));   // 0x00560b70; the data follows the msg_outgoing_t
    if ((o->options & 0x200) != 0) {
        g_rdp_stat->guaranteed_packets_tx += 1;
        g_rdp_stat->guaranteed_bytes_tx += o->size;
        cn->stat.guaranteed_packets_tx += 1;
        cn->stat.guaranteed_bytes_tx += o->size;
        txq_add_tail((int*)&cn->tx_outstanding_packets, outgoing);
    } else {
        g_rdp_stat->best_effort_packets_tx += 1;
        g_rdp_stat->best_effort_bytes_tx += o->size;
        cn->stat.best_effort_packets_tx += 1;
        cn->stat.best_effort_bytes_tx += o->size;
        fast_free(outgoing);
    }
}

// 0x0055f8f0
void __cdecl tx_enqueue_outgoing(connection_t* c, msg_outgoing_t* packet)
{
    unsigned short options = packet->options;

    if ((options & 0x200) == 0 || c->tx_syn_sent != 0) {
        if ((options & 0x200) == 0 || tx_outgoing_msg_in_outstanding_range((int)c, (int*)packet)) {
            if (c->tx_syn_acked != 0 && tx_send_ready((int)c)) {
                if (list_peek_head((int*)&c->tx_virgin_packets) != 0) {
                    txq_add_tail((int*)&c->tx_virgin_packets, (int*)packet);
                    packet = (msg_outgoing_t*)txq_remove_head((int*)&c->tx_virgin_packets);
                }
                tx_send_virgin((int)c, (int*)packet);
            } else {
                txq_add_tail((int*)&c->tx_virgin_packets, (int*)packet);
            }
        } else {
            txq_add_tail((int*)&c->tx_delayed_packets, (int*)packet);
        }
    } else {
        packet->options = (unsigned short)(options | 0x2000);   // SYN
        c->tx_syn_sent = 1;
        tx_send_virgin((int)c, (int*)packet);
    }
}
#pragma optimize("s", on)
