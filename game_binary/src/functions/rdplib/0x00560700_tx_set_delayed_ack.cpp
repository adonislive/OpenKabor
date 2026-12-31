
// 0x00560700 tx_set_delayed_ack
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00560700
void __cdecl tx_set_delayed_ack(connection_t* conn) {
    connection_t* c = conn;
    int val = c->tx_delayed_ack;
    if (!val) {
        c->tx_delayed_ack = 1;
        c->tx_ack_time = time_get_ms() + 0x32;   // 0x00562fe0
    }
}
#pragma optimize("s", on)
