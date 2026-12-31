#include "rdplib.h"

// 0x1003d330 serial_rx_peek (the Mac client's name) -- copies the ring's next bytesToRead bytes to dest and leaves them there; there must be that
// many
void __cdecl serial_rx_peek(serial_rx_t* serial_rx, void* dest, unsigned int bytesToRead)
{
    char* destBase = (char*)dest;
    char* src = serial_rx->read_pos;
    char* destPtr;
    unsigned int available;
    if (src < serial_rx->write_pos) {
        destPtr = destBase;
        available = (int)serial_rx->write_pos - (int)src;
    } else {
        destPtr = destBase;
        available = (serial_rx->max_size - (int)src) + (int)serial_rx->head;
        if (!serial_rx->size) {
            available = 0;
        }
    }
    if (available < bytesToRead) {
        memcpy(destBase, src, available);
        src = serial_rx->head;
        destPtr = destBase + available;
        bytesToRead -= available;
    }
    memcpy(destPtr, src, bytesToRead);
}
