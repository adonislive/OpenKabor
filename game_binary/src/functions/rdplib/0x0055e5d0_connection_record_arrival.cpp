// 0x0055e5d0 connection_record_arrival
// Source shape: zero-cache local on the LEFT of the bit-15 compare.
//   unsigned short m = w & 0x8000;  if (zero != m && ...)
// * `unsigned short` truncation -> the AND constant stays POSITIVE (0x00008000), no sign-extend
// * the compare against the cached-zero LOCAL, written zero-on-the-left, does not match c2's
//   8-bit collapse pattern, so `and ecx,0x8000` + `test cx,cx` survives at ZERO extra bytes
// * `zero` and `m` stay 1-def/1-use temps, so no web is minted and the body does not rotate
// The same idiom: the sibling 0x00560b70 tx_send_packet in this same
// module is written with `int zero = 0;` and compares against it.
#include "rdplib.h"   // rdplib declarations (real names, one header)
// rx_record_packet_arrival 0x005622d0 (rdplib.h)
// tx_abort_connection 0x005603b0 (rdplib.h)
// tx_received_stopped 0x00560630 (rdplib.h)
// rx_record_seqnum_arrival 0x005622e0 (rdplib.h)
// tx_record_ack_arrival 0x0055f5c0 (rdplib.h)
// rx_record_msgid_arrival 0x00562880 (rdplib.h)
// tx_set_delayed_ack 0x00560700 (rdplib.h)

#pragma optimize("gt", on)

// 0x0055e5d0
void __cdecl connection_record_arrival(connection_t* c, rdp_header_t* h, unsigned int* packet_processed)
{
    *packet_processed = 0;
    rx_record_packet_arrival(c);   // 0x005622d0
    unsigned short w = h->options;
    int zero = 0;
    unsigned short m = w & 0x8000;
    if (zero != m && c->tx_connected != 0) {
        tx_abort_connection(c, 0x10000);   // 0x005603b0
        return;
    }
    if (((short)h->options & 0x400) != 0 && c->tx_stopped == 0) {
        tx_received_stopped(c);   // 0x00560630
    }
    rx_record_seqnum_arrival(c, h);   // 0x005622e0
    tx_record_ack_arrival(c, h);   // 0x0055f5c0
    if (((short)h->options & 0x200) != 0) {
        int result = rx_record_msgid_arrival(c, (h->msgid));   // 0x00562880
        *packet_processed = result;
        if (result != 0) {
            g_rdp_stat->duplicate_packets_rx++;
            g_rdp_stat->duplicate_bytes_rx += h->data_size;
            c->stat.duplicate_packets_rx++;
            c->stat.duplicate_bytes_rx += h->data_size;
        } else {
            g_rdp_stat->guaranteed_packets_rx++;
            g_rdp_stat->guaranteed_bytes_rx += h->data_size;
            c->stat.guaranteed_packets_rx++;
            c->stat.guaranteed_bytes_rx += h->data_size;
        }
    } else {
        if (h->data_size > 0) {
            g_rdp_stat->best_effort_packets_rx++;
            g_rdp_stat->best_effort_bytes_rx += h->data_size;
            c->stat.best_effort_packets_rx++;
            c->stat.best_effort_bytes_rx += h->data_size;
        }
    }
    g_rdp_stat->header_bytes_rx += h->header_size;
    c->stat.header_bytes_rx += h->header_size;
    if (((short)h->options & 0x200) != 0) {
        tx_set_delayed_ack(c);   // 0x00560700
    }
}
