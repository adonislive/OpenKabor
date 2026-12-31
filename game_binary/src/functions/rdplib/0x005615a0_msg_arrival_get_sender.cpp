#include "EQPlayer.h"
#include "EQ_PC.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)


// 0x005615a0 msg_arrival_get_sender
connection_t* __cdecl msg_arrival_get_sender(const msg_arrival_t* message_id) {
    return message_id->sender;
}
