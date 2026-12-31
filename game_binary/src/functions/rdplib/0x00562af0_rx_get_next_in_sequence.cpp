// 0x00562af0 rx_get_next_in_sequence
// /Ot; entry==0 explicit early return 0 (xor, shares w/ mismatch); data==0 falls to bottom
// return item (skip-xor, chain flows -> coalesce); mismatch else item=0 (xor at bottom)

// list_remove_head 0x00561e10 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00562af0
msg_arrival_t* __cdecl rx_get_next_in_sequence(connection_t* c, unsigned char message_sequence)
{
    unsigned int queue_index = message_sequence & 0xff;
    rdp_link_t* head = c->rx_sequencer[queue_index].list.head;
    if (head == 0) {
        return 0;
    }
    msg_arrival_t* m = (msg_arrival_t*)head->item;
    int item = (int)m;
    if (m != 0) {
        char current_sequence = (char)c->rx_guaranteed_stream_seqnum[queue_index];
        if (current_sequence == (char)m->stream_seqnum) {
            c->rx_guaranteed_stream_seqnum[queue_index] = current_sequence + 1;
            item = (int)list_remove_head((list_t*)&c->rx_sequencer[queue_index]);   // 0x00561e10
        } else {
            item = 0;
        }
    }
    return (msg_arrival_t*)item;
}
#pragma optimize("", on)
