#include "rdplib.h"

// 0x1003b520 rx_in_sequence (the Mac client's name) -- 1 when an unreliable message of a stream is newer than all before it, otherwise 0: then it
// came too late
unsigned int __cdecl rx_in_sequence(connection_t* c, msg_arrival_t* message)
{
    int result = 1;
    unsigned short* storedSeq = &c->rx_best_effort_stream_seqnum[message->stream];
    unsigned short newSeq = message->seqnum;
    if ((short)(newSeq - *storedSeq) >= 0)
        *storedSeq = newSeq + 1;
    else
        result = 0;
    return result;
}
