#include "EQPlayer.h"
#include "EQ_PC.h"

#include "rdplib.h"   // rdplib declarations (real names, one header)


// 0x00561410 msg_arrival_init
#pragma optimize("t", on)
// 0x00561410
void __cdecl msg_arrival_init(msg_arrival_t* msg, unsigned short type) {
    msg_arrival_t* m = msg;
    m->rxq_link.item = m;
    unsigned short* dataPtr = &m->fragid;
    m->rxq_link.key = dataPtr;
    m->fragments_collected = 0;
    *dataPtr = type;
    m->sender = 0;
}
#pragma optimize("", on)
