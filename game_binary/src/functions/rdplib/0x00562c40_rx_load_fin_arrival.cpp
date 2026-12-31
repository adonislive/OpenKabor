#include "EQPlayer.h"
#include "EQ_PC.h"

#include "rdplib.h"   // rdplib declarations (real names, one header)


// 0x00562c40 rx_load_fin_arrival
#pragma optimize("t", on)
// 0x00562c40
msg_arrival_t* __cdecl rx_load_fin_arrival(connection_t* c) {
    int pending = (int)c->rx_fin_storage;
    c->rx_fin_storage = 0;
    return (msg_arrival_t*)pending;
}
#pragma optimize("", on)
