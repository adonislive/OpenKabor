#include "rdplib.h"

// 0x100392d0 connection_create (the Mac client's name) -- gets the memory of both sides. In this version there is none: tx_create and rx_create only
// return 0
unsigned int __cdecl connection_create(connection_t* c)
{
    int err = tx_create(c);
    if (!err) {
        err = rx_create(c);
    }
    return err;
}
