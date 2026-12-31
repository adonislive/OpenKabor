#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// 0x0055ec90
void __cdecl connection_set_send_buffer_size(connection_t* c, unsigned int size) {
    c->tx_send_buffer_size = size;
}
