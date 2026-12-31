#include "EQPlayer.h"
#include "EQ_PC.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)


// 0x00562c60 rx_save_fin_arrival
// Stores message ptr and copies sequence info
// 0x00562c60
void __cdecl rx_save_fin_arrival(connection_t* c, msg_arrival_t* m) {
    c->rx_fin_storage = m;
    c->rx_fin_recvd = 1;
    c->rx_fin_msgid = m->msgid;
}
