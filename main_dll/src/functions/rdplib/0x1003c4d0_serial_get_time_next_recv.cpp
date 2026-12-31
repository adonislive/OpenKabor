#include "rdplib.h"

// 0x1003c4d0 serial_get_time_next_recv (the Mac client's name) -- when rdp_io_thread is to look at the serial line again
unsigned int __cdecl serial_get_time_next_recv(serial_t* serial)
{
    EnterCriticalSection(&serial->lock);
    unsigned int nextTime = serial->time_next_recv;
    LeaveCriticalSection(&serial->lock);
    return nextTime;
}
