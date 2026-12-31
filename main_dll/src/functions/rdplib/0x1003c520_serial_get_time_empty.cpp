#include "rdplib.h"

// 0x1003c520 serial_get_time_empty (the Mac client's name) -- when the line will have carried what is written to it, the first write not counted: at
// 57600 bits a second and 9 bits a byte
unsigned int __cdecl serial_get_time_empty(serial_t* serial)
{
    EnterCriticalSection(&serial->lock);
    unsigned int bytesQueued = serial->tx_in_progress.bytes;
    if (bytesQueued > 0) {
        bytesQueued -= ((serial_tx_buf_t*)list_peek_head(&serial->tx_in_progress.list))->write_size;
    }
    LeaveCriticalSection(&serial->lock);
    time_get_ms();   // the DLL asks for the time twice
    return time_get_ms() + bytesQueued * 9000 / 0xe100;
}
