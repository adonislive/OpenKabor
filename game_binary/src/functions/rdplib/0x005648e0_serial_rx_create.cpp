
// 0x005648e0 serial_rx_create


#include <stdlib.h>  // malloc (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x005648e0
unsigned int __cdecl serial_rx_create(serial_rx_t* bufferPtr, unsigned int bufferSize)
{
    serial_rx_t* rx = bufferPtr;
    int result = 0;
    void* p = malloc(bufferSize);  // 0x005c8414
    rx->head = (char*)p;
    if (!p) {
        result = 2;
    } else {
        rx->write_pos = (char*)p;
        rx->read_pos = (char*)p;
        rx->max_size = bufferSize;
    }
    return result;
}
#pragma optimize("", on)
