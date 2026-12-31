#include "rdplib.h"

// 0x1003c4b0 serial_set_time_next_recv (the Mac client's name) -- sets when rdp_io_thread is to look at the serial line again
void __cdecl serial_set_time_next_recv(serial_t* serial, unsigned int time)
{
    EnterCriticalSection(&serial->lock);
    serial->time_next_recv = time;
    LeaveCriticalSection(&serial->lock);
}
