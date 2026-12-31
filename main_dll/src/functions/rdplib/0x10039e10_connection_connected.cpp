#include "rdplib.h"

// 0x10039e10 connection_connected (the Mac client's name) -- 1 until the connection is dropped, also before the other side has answered; then 0
unsigned int __cdecl connection_connected(connection_t* c)
{
    return c->tx_connected;
}
