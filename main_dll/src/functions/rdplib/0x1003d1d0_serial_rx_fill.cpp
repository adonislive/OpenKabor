#include "rdplib.h"

// 0x1003d1d0 serial_rx_fill (the Mac client's name) -- reads from file into the ring until it is full or no more has come. It waits for a read that
// Windows doesn't finish at once
void __cdecl serial_rx_fill(serial_rx_t* serial_rx, void* file)
{
    unsigned long bytesRead;
    unsigned int bytesToRead;
    do {
        unsigned int writePos = (unsigned int)serial_rx->write_pos;
        if (writePos < (unsigned int)serial_rx->read_pos) {
            bytesToRead = (unsigned int)serial_rx->read_pos - writePos;
        } else {
            bytesToRead = ((int)serial_rx->head - writePos) + serial_rx->max_size;
            if (serial_rx->size == serial_rx->max_size) {
                return;
            }
        }
        if (bytesToRead == 0) {
            return;
        }
        OVERLAPPED overlapped;
        memset(&overlapped, 0, sizeof(overlapped));
        int readResult = ReadFile(file, (void*)writePos, bytesToRead, &bytesRead, &overlapped);
        if (readResult == 0 && GetLastError() == ERROR_IO_PENDING) {
            readResult = GetOverlappedResult(file, &overlapped, &bytesRead, 1);
            if (readResult == 0) {
                bytesRead = 0;
            }
        }
        if (readResult != 0) {
            serial_rx->write_pos = serial_rx->write_pos + bytesRead;
            if (serial_rx->write_pos == serial_rx->head + serial_rx->max_size) {
                serial_rx->write_pos = serial_rx->head;
            }
            serial_rx->size = serial_rx->size + bytesRead;
        } else {
            timeGetTime();
            GetLastError();
        }
    } while (bytesRead >= bytesToRead);
}
