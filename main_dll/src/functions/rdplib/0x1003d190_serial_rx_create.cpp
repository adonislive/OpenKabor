#include <stdlib.h>
#include "rdplib.h"

// 0x1003d190 serial_rx_create (the Mac client's name) -- gets the memory for a ring of bufferSize bytes. Returns 0, or 2 without memory
unsigned int __cdecl serial_rx_create(serial_rx_t* serial_rx, unsigned int bufferSize)
{
    int result = 0;
    char* memory = (char*)malloc(bufferSize);
    serial_rx->head = memory;
    if (!memory) {
        result = 2;
    } else {
        serial_rx->write_pos = memory;
        serial_rx->read_pos = memory;
        serial_rx->max_size = bufferSize;
    }
    return result;
}
