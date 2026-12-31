#include "EQPlayer.h"
#include "EQ_PC.h"

#include "rdplib.h"   // rdplib declarations (real names, one header)


// 0x00561510 msg_arrival_init_disconnect_msg
extern "C" void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
#pragma optimize("t", on)
// 0x00561510
void __cdecl msg_arrival_init_disconnect_msg(msg_arrival_t* node, connection_t* conn) {
    msg_arrival_t* m = node;
    memset(m, 0, sizeof(msg_arrival_t));
    m->rxq_link.key = 0;
    m->rxq_link.item = m;
    m->sender = conn;
}
#pragma optimize("", on)
#pragma function(memset)
