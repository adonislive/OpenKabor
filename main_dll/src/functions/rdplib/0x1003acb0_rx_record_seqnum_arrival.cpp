#include "rdplib.h"

// 0x1003acb0 rx_record_seqnum_arrival (the Mac client's name) -- notes a packet's number in rx_recent_seqnum_history, counts it, and every 16000
// packets moves the streams' lowest packet numbers up to the one before this. Mistake of the DLL: the history has 64 bits, but the bit for a late packet
// is made with 32. One that is 32 or 64 behind marks all from 32 to 64 behind; one 33 to 63 behind marks the packet 32 nearer instead of itself
void __cdecl rx_record_seqnum_arrival(connection_t* c, rdp_header_t* header)
{
    short seq_diff = header->seqnum - c->rx_highest_seqnum_received;

    if (seq_diff < 0) {
        // a late one: bit 0 of the history is the packet right before the highest
        int bit_mask = 1 << (-1 - seq_diff);
        c->rx_recent_seqnum_history |= (__int64)bit_mask;
        g_rdp_stat->packets_rx_out_of_sequence++;   // 0x1005aacc
        int pkt_size = header->data_size + header->header_size;
        g_rdp_stat->bytes_rx_out_of_sequence += pkt_size;   // 0x1005aacc
        c->stat.packets_rx_out_of_sequence++;
        int pkt_size_again = header->data_size + header->header_size;
        c->stat.bytes_rx_out_of_sequence += pkt_size_again;
    } else {
        g_rdp_stat->packets_rx_in_sequence++;   // 0x1005aacc
        int pkt_size = header->data_size + header->header_size;
        g_rdp_stat->bytes_rx_in_sequence += pkt_size;   // 0x1005aacc
        c->stat.packets_rx_in_sequence++;
        int pkt_size_again = header->data_size + header->header_size;
        c->stat.bytes_rx_in_sequence += pkt_size_again;

        // the new highest: the history moves up by the difference, and the old highest gets its bit
        if ((unsigned short)seq_diff > 0x40) {   // more than the history has bits
            c->rx_recent_seqnum_history = 0;
        } else {
            unsigned __int64* historyBits = &c->rx_recent_seqnum_history;
            *historyBits = (*historyBits << 1) | 1;
            seq_diff--;
            *historyBits <<= seq_diff;
        }

        c->rx_highest_seqnum_received = header->seqnum;
    }

    // rx_in_sequence compares 16-bit numbers, so a stream that is quiet for long must not fall too far behind
    short pkt_seq = header->seqnum;
    if ((short)(pkt_seq - c->rx_best_effort_stream_seqnum_reset) > 0x3e80) {   // 16000
        c->rx_best_effort_stream_seqnum_reset = pkt_seq - 1;
        short* streamSeqnum = (short*)c->rx_best_effort_stream_seqnum;
        int i = RDP_MAX_STREAMS;
        do {
            *streamSeqnum = c->rx_best_effort_stream_seqnum_reset;
            streamSeqnum++;
        } while (--i);
    }
}
