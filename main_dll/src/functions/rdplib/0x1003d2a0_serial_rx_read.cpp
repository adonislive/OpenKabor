#include "rdplib.h"

// 0x1003d2a0 serial_rx_read (the Mac client's name) -- takes bytesToRead bytes out of the ring and puts them into dest; when dest is 0 it drops them.
// There must be that many: otherwise it never ends
void __cdecl serial_rx_read(serial_rx_t* serial_rx, void* dest, unsigned int bytesToRead)
{
    char* destPtr = (char*)dest;
    while (bytesToRead > 0) {
        unsigned int copySize;
        unsigned int bytesAvail;
        if (serial_rx->read_pos < serial_rx->write_pos) {
            bytesAvail = serial_rx->write_pos - serial_rx->read_pos;
        } else {
            bytesAvail = serial_rx->head - serial_rx->read_pos + serial_rx->max_size;
            if (serial_rx->size == 0) bytesAvail = 0;
        }
        copySize = bytesAvail;
        if (bytesToRead < bytesAvail) copySize = bytesToRead;
        if (destPtr != 0) {
            memcpy(destPtr, serial_rx->read_pos, copySize);
            destPtr += copySize;
        }
        bytesToRead -= copySize;
        serial_rx->read_pos += copySize;
        if (serial_rx->read_pos == serial_rx->head + serial_rx->max_size) {
            serial_rx->read_pos = serial_rx->head;
        }
        serial_rx->size -= copySize;
    }
}
