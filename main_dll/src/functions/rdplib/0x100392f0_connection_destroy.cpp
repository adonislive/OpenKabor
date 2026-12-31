#include "rdplib.h"

// 0x100392f0 connection_destroy (the Mac client's name) -- frees what the connection holds, but not the connection itself
void __cdecl connection_destroy(connection_t* c)
{
    tx_destroy(c);
    rx_destroy(c);
    DeleteCriticalSection(&c->cn_lock);
}
