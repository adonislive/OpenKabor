#include "rdplib.h"

// 0x1003b4c0 rx_get_next_in_sequence (the Mac client's name) -- takes the message that is the stream's next out of its queue. Returns it, or 0 when
// it hasn't come yet
msg_arrival_t* __cdecl rx_get_next_in_sequence(connection_t* c, unsigned char stream)
{
    list_t* queue = &c->rx_sequencer[stream];
    msg_arrival_t* message = (msg_arrival_t*)list_peek_head(queue);
    if (message) {
        if (c->rx_guaranteed_stream_seqnum[stream] == message->stream_seqnum) {
            c->rx_guaranteed_stream_seqnum[stream]++;
            return (msg_arrival_t*)list_remove_head(queue);
        }
        message = 0;
    }
    return message;
}
