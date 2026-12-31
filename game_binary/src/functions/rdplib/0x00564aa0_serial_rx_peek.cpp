// 0x00564aa0 serial_rx_peek
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

#pragma optimize("t", on)
// 0x00564aa0
void __cdecl serial_rx_peek(serial_rx_t* buf, void* dest, unsigned int bytesToCopy)
{
    serial_rx_t* rx = buf;
    char* destBase = (char*)dest;
    char* src = rx->read_pos;
    char* destPtr;
    unsigned int available;

    if (src < rx->write_pos) {   // up to the write position, or to the end of the ring
        destPtr = destBase;
        available = (int)rx->write_pos - (int)src;
    } else {
        destPtr = destBase;
        available = (rx->max_size - (int)src) + (int)rx->head;
        if (!rx->size) {
            available = 0;
        }
    }

    if (available < bytesToCopy) {
        memcpy(destBase, src, available);
        src = rx->head;
        destPtr = destBase + available;
        bytesToCopy -= available;
    }

    memcpy(destPtr, src, bytesToCopy);
}
