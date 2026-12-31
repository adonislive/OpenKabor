#include "EQPlayer.h"
#include "EQ_PC.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)


// 0x00561570 msg_arrival_get_size
unsigned int __cdecl msg_arrival_get_size(const msg_arrival_t* messageId) {
    return messageId->size;
}
