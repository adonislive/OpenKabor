#include "EQPlayer.h"
#include "EQ_PC.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)


// 0x005615b0 msg_arrival_has_fin
unsigned int __cdecl msg_arrival_has_fin(const msg_arrival_t* messageID) {
    return (messageID->options & 0x4000) >> 0xe;   // RDP_FLAG_FIN
}
