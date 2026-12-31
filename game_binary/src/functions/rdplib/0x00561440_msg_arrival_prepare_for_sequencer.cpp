#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00561440 msg_arrival_prepare_for_sequencer
void __cdecl msg_arrival_prepare_for_sequencer(msg_arrival_t* dataStruct) {
    msg_arrival_t* m = dataStruct;
    m->rxq_link.key = &m->stream_seqnum;
}
