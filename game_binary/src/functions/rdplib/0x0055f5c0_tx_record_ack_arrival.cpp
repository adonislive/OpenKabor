#include <stdio.h>  // sprintf (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x0055f5c0 tx_record_ack_arrival

extern "C" unsigned short __stdcall ntohs(unsigned short);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub)
// getbit 0x005646c0 (rdplib.h)
// tx_handle_ack 0x0055f0e0 (rdplib.h)
// bitarray_copy 0x00564580 (rdplib.h)
// list_remove_head 0x00561e10 (rdplib.h)
// tx_enqueue_outgoing 0x0055f8f0 (rdplib.h)
// bitarray_clearbit 0x00564680 (rdplib.h)

inline int GetNextNode(int node)   // the item of a list's head link, or 0
{
    int result;
    if (node != 0) {
        result = (int)((rdp_link_t*)node)->item;
    } else {
        result = 0;
    }
    return result;
}

#pragma optimize("gt", on)
// 0x0055f5c0
void __cdecl tx_record_ack_arrival(connection_t* connection, rdp_header_t* packet_header)
{
    unsigned short* ack_data;
    unsigned short options;
    unsigned short sequence_number;
    unsigned short sequence_number_00;
    unsigned short count;
    unsigned int ack_bit;
    int total_bytes;
    int queue_item;
    int next_item;
    int head_item;
    unsigned int bit_test_result;
    unsigned short negative_offset;
    unsigned int bit_value;
    short bit_count;
    unsigned short seq_diff;
    unsigned short packet_flags;
    unsigned int offset_value;
    unsigned short sequence_diff;
    unsigned short bitIndex;
    unsigned int value;
    short packets_resent;
    int* list;
    char debug_message[252];
    rdp_stat* network_stats;
    unsigned __int64* counter;

    ack_data = packet_header->ack;
    options = packet_header->options;
    sequence_diff = 0;
    bitIndex = 0;
    packets_resent = 0;
    if ((options & 4) != 0) {
        sequence_number = ntohs(*ack_data++);   // 0x0056cf66
        sprintf(debug_message, "ackthru [%u", sequence_number);  // 0x005c5f6c; 0x006268d4
        if (0 < (short)(sequence_number - (short)connection->tx_acked_thru)) {
            bitarray_t* mask = &connection->tx_outstanding_packet_mask;
            do {
                ack_bit = ((char)getbit(mask->bits, (unsigned int)bitIndex));
                if ((char)ack_bit != 0) {
                    tx_handle_ack(connection, ((short)connection->tx_acked_thru + bitIndex + 1));   // 0x0055f0e0
                    packets_resent = packets_resent + 1;
                }
                bitIndex = bitIndex + 1;
                seq_diff = sequence_number - (short)connection->tx_acked_thru;
            } while (0 < (short)(seq_diff - bitIndex));
            if (0 < bitIndex) {
                bitarray_copy(mask, mask->bits, (unsigned int)bitIndex, (0x200));   // 0x00564580
                connection->tx_acked_thru = sequence_number;
                list = (int*)&connection->tx_delayed_packets;
                while ((queue_item = (int)((txq_t*)list)->list.head, queue_item != 0 &&
                       (((rdp_link_t*)queue_item)->item != 0))) {
                    next_item = GetNextNode((int)connection->tx_delayed_packets.list.head);
                    if (0 <= (short)(((short)((msg_outgoing_t*)next_item)->msgid - (short)connection->tx_acked_thru) - 0x78))   // outside the window
                        break;
                    queue_item = (int)list_remove_head((list_t*)list);   // 0x00561e10
                    if (queue_item != 0) {
                        ((txq_t*)list)->queue_size =
                            ((txq_t*)list)->queue_size - ((msg_outgoing_t*)queue_item)->size;
                    }
                    tx_enqueue_outgoing(connection, (msg_outgoing_t*)queue_item);   // 0x0055f8f0
                }
            }
        }
        sequence_diff = sequence_number - (short)connection->tx_acked_thru;
    }
    else {
        if ((options & 8) == 0) goto LAB_0055f77a;
        sequence_number_00 = ntohs(*ack_data++);   // 0x0056cf66
        sequence_diff = sequence_number_00 - (short)connection->tx_acked_thru;
        if ((0 < (short)sequence_diff) &&
            (bit_test_result = ((char)bitarray_clearbit(&connection->tx_outstanding_packet_mask, sequence_diff - 1)),   // 0x00564680
             (char)bit_test_result != 0)) {
            tx_handle_ack(connection, (sequence_number_00));
            packets_resent = 1;
        }
        sprintf(debug_message, "maskoffset [%u", sequence_number_00);  // 0x005c5f6c; 0x006268c4
    }
LAB_0055f77a:
    bit_count = (options & 0xf0) >> 4;
    count = bit_count + 2;
    bit_count <<= 3;
    if (((unsigned char)packet_header->options & 0xc) != 0) {
        if (packet_header->data_size == 0) {
            network_stats = g_rdp_stat;
            counter = &network_stats->ack_only_packets_rx;
            (*counter)++;
            connection->stat.ack_only_packets_rx += 1;
        } else {
            network_stats = g_rdp_stat;
            counter = &network_stats->ack_and_data_packets_rx;
            (*counter)++;
            connection->stat.ack_and_data_packets_rx += 1;
        }
    }
    negative_offset = 0;
    if ((short)sequence_diff < 0) {
        negative_offset = -sequence_diff;
        sequence_diff = 0;
        bit_count = bit_count - negative_offset;
    }
    total_bytes = bit_count;
    packet_flags = 0;
    if (0 < total_bytes) {
        value = 0;
        do {
            bit_value = ((char)getbit((unsigned char*)((int)ack_data), negative_offset + value));
            if (((char)bit_value != 0) &&
                (value = ((char)bitarray_clearbit(&connection->tx_outstanding_packet_mask, sequence_diff + value)),   // 0x00564680
                 (char)value != 0)) {
                tx_handle_ack(connection, ((short)connection->tx_acked_thru + packet_flags + 1 + sequence_diff));   // 0x0055f0e0
                packets_resent = packets_resent + 1;
            }
            packet_flags = packet_flags + 1;
            value = (unsigned int)packet_flags;
        } while ((int)value < total_bytes);
    }
    if (packets_resent == 0) {
        network_stats = g_rdp_stat;
        network_stats = (rdp_stat*)&network_stats->duplicate_acks;   // label: the pointer walks to the counter, as the original's does
        *(unsigned __int64*)network_stats += 1;
        network_stats = g_rdp_stat;
        network_stats = (rdp_stat*)&network_stats->bytes_in_duplicate_acks;
        *(unsigned __int64*)network_stats += (int)count;
        connection->stat.duplicate_acks += 1;
        connection->stat.bytes_in_duplicate_acks += count;
    }
    return;
}
#pragma optimize("s", on)
