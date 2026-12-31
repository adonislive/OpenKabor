
// 0x0055e160 connection_create
#include "rdplib.h"   // rdplib declarations (real names, one header)
// tx_create 0x0055efc0 (rdplib.h)
// rx_create 0x00562130 (rdplib.h)
#pragma optimize("t", on)
// 0x0055e160
unsigned int __cdecl connection_create(connection_t* c) {   // returns the tx_create 0x0055efc0 / rx_create 0x00562130 result, which callers use
    int err = tx_create(c);   // 0x0055efc0
    if (!err) {
        err = rx_create(c);   // 0x00562130
    }
    return err;
}
#pragma optimize("s", on)
