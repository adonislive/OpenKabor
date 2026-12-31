#include "rdplib.h"

// 0x1003ab40 rx_create (the Mac client's name) -- gets the receiving side's memory. In this version there is none, so it only returns 0
unsigned int __cdecl rx_create(connection_t* c)
{
    return 0;
}

// tx_create (the Mac client's name): the same body; the DLL has one copy for both, at 0x1003ab40.
unsigned int __cdecl tx_create(connection_t* c)
{
    return 0;
}
