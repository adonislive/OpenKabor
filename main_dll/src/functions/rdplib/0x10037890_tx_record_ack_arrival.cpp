#include <stdio.h>
#include "rdplib.h"

// 0x10037890 tx_record_ack_arrival (the Mac client's name) -- takes over the ack of a packet: calls tx_handle_ack for every message that it acknowledges,
// and tx_enqueue_outgoing for the messages of tx_delayed_packets that now fit into the window. debug_message is written and never used
void __cdecl tx_record_ack_arrival(connection_t* c, rdp_header_t* header)
{
    unsigned short* ack_data = header->ack;
    unsigned short options = header->options;
    unsigned short sequence_diff = 0;
    unsigned short bitIndex = 0;
    short newly_acked = 0;
    unsigned short sequence_number;
    unsigned short ack_size;
    short bit_count;
    unsigned short negative_offset;
    unsigned short i;
    char debug_message[252];

    if ((options & RDP_FLAG_ACKTHRU) != 0) {
        sequence_number = ntohs(*ack_data++);
        sprintf(debug_message, "ackthru [%u", sequence_number);
        if (0 < (short)(sequence_number - c->tx_acked_thru)) {
            bitarray_t* mask = &c->tx_outstanding_packet_mask;
            do {
                if (getbit(mask->bits, bitIndex)) {
                    tx_handle_ack(c, c->tx_acked_thru + bitIndex + 1);
                    newly_acked++;
                }
                bitIndex++;
            } while (0 < (short)(sequence_number - c->tx_acked_thru - bitIndex));
            if (0 < bitIndex) {
                bitarray_copy(mask, mask->bits, bitIndex, sizeof(mask->bits));
                c->tx_acked_thru = sequence_number;
                txq_t* delayed = &c->tx_delayed_packets;
                while (list_peek_head(&delayed->list) != 0) {
                    msg_outgoing_t* message = (msg_outgoing_t*)list_peek_head(&delayed->list);
                    if (0 <= (short)(message->msgid - c->tx_acked_thru - RDP_WINDOW))       // outside the window
                        break;
                    message = (msg_outgoing_t*)list_remove_head(&delayed->list);
                    if (message != 0)
                        delayed->queue_size -= message->size;
                    tx_enqueue_outgoing(c, message);
                }
            }
        }
        sequence_diff = sequence_number - c->tx_acked_thru;
    } else if ((options & RDP_FLAG_MASKOFFSET) != 0) {
        sequence_number = ntohs(*ack_data++);
        sequence_diff = sequence_number - c->tx_acked_thru;
        if (0 < (short)sequence_diff && bitarray_clearbit(&c->tx_outstanding_packet_mask, sequence_diff - 1)) {
            tx_handle_ack(c, sequence_number);
            newly_acked = 1;
        }
        sprintf(debug_message, "maskoffset [%u", sequence_number);
    }

    bit_count = (options & RDP_FLAG_ACK_MASK_LENGTH) >> 4;
    ack_size = bit_count + 2;
    bit_count <<= 3;
    if ((header->options & (RDP_FLAG_ACKTHRU | RDP_FLAG_MASKOFFSET)) != 0) {
        if (header->data_size == 0) {
            g_rdp_stat->ack_only_packets_rx++;   // 0x1005aacc
            c->stat.ack_only_packets_rx++;
        } else {
            g_rdp_stat->ack_and_data_packets_rx++;   // 0x1005aacc
            c->stat.ack_and_data_packets_rx++;
        }
    }
    negative_offset = 0;
    if ((short)sequence_diff < 0) {
        negative_offset = -sequence_diff;
        sequence_diff = 0;
        bit_count -= negative_offset;
    }
    for (i = 0; i < bit_count; i++) {
        if (getbit((unsigned char*)ack_data, negative_offset + i) &&
            bitarray_clearbit(&c->tx_outstanding_packet_mask, sequence_diff + i)) {
            tx_handle_ack(c, c->tx_acked_thru + i + 1 + sequence_diff);
            newly_acked++;
        }
    }
    if (newly_acked == 0) {
        g_rdp_stat->duplicate_acks++;   // 0x1005aacc
        g_rdp_stat->bytes_in_duplicate_acks += ack_size;   // 0x1005aacc
        c->stat.duplicate_acks++;
        c->stat.bytes_in_duplicate_acks += ack_size;
    }
}
