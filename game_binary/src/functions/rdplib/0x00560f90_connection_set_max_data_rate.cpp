#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00560f90
unsigned int __cdecl connection_set_max_data_rate(connection_t* conn, unsigned int newRate) {
    connection_t* c = conn;
    int old = c->tx_bandwidth.bandwidth;
    c->tx_bandwidth.bandwidth = newRate;
    return old;
}
