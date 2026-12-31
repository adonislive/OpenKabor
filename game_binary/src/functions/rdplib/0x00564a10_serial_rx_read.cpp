// COMPILE_FLAGS: /O1 /Ot /GX-
// 0x00564a10 serial_rx_read

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void* memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

// 0x00564a10
void __cdecl serial_rx_read(serial_rx_t* buf, void* dest, unsigned int bytesToRead)   // dest 0: skip the bytes
{
    char* destPtr = (char*)dest;
    if (bytesToRead <= 0) return;

    do {
        unsigned int copySize;
        unsigned int readPos = (unsigned int)buf->read_pos;
        unsigned int writePos = (unsigned int)buf->write_pos;
        unsigned int bytesAvail;   // up to the write position, or to the end of the ring
        if (readPos < writePos) {
            bytesAvail = writePos - readPos;
        } else {
            bytesAvail = ((unsigned int)buf->head - readPos) + buf->max_size;
            if (buf->size == 0) bytesAvail = 0;
        }

        copySize = bytesAvail;
        if (bytesToRead < bytesAvail) copySize = bytesToRead;

        if (destPtr != 0) {
            memcpy(destPtr, buf->read_pos, copySize);
            destPtr += copySize;
        }

        bytesToRead -= copySize;
        buf->read_pos += copySize;
        if (buf->read_pos == buf->head + buf->max_size) {
            buf->read_pos = buf->head;
        }
        buf->size -= copySize;
    } while (bytesToRead > 0);
}
