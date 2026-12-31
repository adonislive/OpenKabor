#include "rdplib.h"

// 0x1003c4f0 serial_tx_ready (the Mac client's name) -- 1 when at most one write is still going on, otherwise 0
unsigned int __cdecl serial_tx_ready(serial_t* serial)
{
    EnterCriticalSection(&serial->lock);
    unsigned int writes = serial->tx_in_progress.list.size;
    LeaveCriticalSection(&serial->lock);
    return writes < 2;
}
