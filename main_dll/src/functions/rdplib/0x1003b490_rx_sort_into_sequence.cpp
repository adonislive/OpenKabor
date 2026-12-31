#include "rdplib.h"

// 0x1003b490 rx_sort_into_sequence (the Mac client's name) -- puts a reliable message of a stream into the stream's queue, sorted by stream_seqnum
void __cdecl rx_sort_into_sequence(connection_t* c, msg_arrival_t* message)
{
    list_insert(&c->rx_sequencer[message->stream], message);
}
