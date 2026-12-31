#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x0055ecc0
void* __cdecl connection_get_remote_addr(connection_t* c) {   // void*, not rdp-main2's sockaddr*: a sockaddr in rdplib.h builds 0 of 4
    return &c->tx_remote_addr;
}
