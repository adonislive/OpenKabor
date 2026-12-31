// 0x005622e0 rx_record_seqnum_arrival
// ESI=c, EDI=h, EBP=0 (zero cache), BX=seq_diff

#include "rdplib.h"   // rdplib declarations (real names, one header)

#pragma optimize("gt", on)
// 0x005622e0
void __cdecl rx_record_seqnum_arrival(connection_t* c, rdp_header_t* h) {
    int zero = 0;
    short seq_diff = (short)h->seqnum - (short)c->rx_highest_seqnum_received;

    if (seq_diff < 0) {
        // Negative: out-of-order packet — set bit in bitmap
        int bit_mask = 1 << (-1 - (int)seq_diff);
        c->rx_recent_seqnum_history |= (__int64)bit_mask;
        g_rdp_stat->packets_rx_out_of_sequence++;
        int pkt_size = (unsigned int)h->data_size + (unsigned int)h->header_size;
        g_rdp_stat->bytes_rx_out_of_sequence += pkt_size;
        c->stat.packets_rx_out_of_sequence++;
        int pkt_size2 = (unsigned int)h->data_size + (unsigned int)h->header_size;
        c->stat.bytes_rx_out_of_sequence += pkt_size2;
    } else {
        // Non-negative: in-order or expected packet
        g_rdp_stat->packets_rx_in_sequence++;
        int pkt_size = (unsigned int)h->data_size + (unsigned int)h->header_size;
        g_rdp_stat->bytes_rx_in_sequence += pkt_size;
        c->stat.packets_rx_in_sequence++;
        int pkt_size2 = (unsigned int)h->data_size + (unsigned int)h->header_size;
        c->stat.bytes_rx_in_sequence += pkt_size2;

        // Update bitmap
        if ((unsigned short)seq_diff > 0x40) {
            // Clear bitmap
            c->rx_recent_seqnum_history = zero;
        } else {
            // Shift bitmap left by 1, set bit 0, then shift by (seq_diff-1)
            unsigned __int64* bitmap = &c->rx_recent_seqnum_history;
            *bitmap = (*bitmap << 1) | 1;
            seq_diff--;
            *bitmap <<= (int)seq_diff;
        }

        // Update last sequence
        c->rx_highest_seqnum_received = (short)h->seqnum;
    }

    // Common tail: check if sequence jumped far
    short pkt_seq = (short)h->seqnum;
    if ((short)(pkt_seq - (short)c->rx_best_effort_stream_seqnum_reset) > 0x3e80) {
        c->rx_best_effort_stream_seqnum_reset = pkt_seq - 1;
        short* hist = (short*)c->rx_best_effort_stream_seqnum;
        int i = 0x14;
        do {
            *hist = (short)c->rx_best_effort_stream_seqnum_reset;
            hist++;
        } while (--i);
    }
}
#pragma optimize("s", on)
