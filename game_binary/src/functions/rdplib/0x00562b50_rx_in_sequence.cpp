
// 0x00562b50 rx_in_sequence
// __cdecl, 2 args (c, m), returns unsigned int
// Original: XOR ECX,ECX + MOV CL,byte (zero-ext via XOR+MOV, not MOVZX)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00562b50
unsigned int __cdecl rx_in_sequence(connection_t* c, msg_arrival_t* m)
{
    int result = 1;
    short* storedSeq = (short*)&c->rx_best_effort_stream_seqnum[m->stream];
    short newSeq = (short)m->seqnum;
    if ((short)(newSeq - *storedSeq) >= 0)
        *storedSeq = newSeq + 1;
    else
        result = 0;
    return result;
}
#pragma optimize("", on)
