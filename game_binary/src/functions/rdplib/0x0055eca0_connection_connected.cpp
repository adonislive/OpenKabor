#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x0055eca0
unsigned int __cdecl connection_connected(connection_t* c) {
    return c->tx_connected;
}
