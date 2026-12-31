#include "rdplib.h"

// 0x1003c130 serial_tx_write (the Mac client's name) -- starts a write; buf is freed when that is done. Returns 0, 5 when Windows has no memory for
// it, or 1 for another error: then file is -1, so that nothing reads the line any more
unsigned int __cdecl serial_tx_write(serial_t* serial, serial_tx_buf_t* buf)
{
    unsigned long written;
    unsigned int result = 0;

    if (WriteFile(serial->file, buf + 1, buf->write_size, &written, &buf->o)) {   // the frame follows the serial_tx_buf_t
        if (written == buf->write_size)
            serial->stats.instant_writes++;
        else
            serial->stats.partial_writes++;
        CloseHandle(buf->o.hEvent);
        fast_free(buf);
    } else {
        unsigned long error = GetLastError();
        if (error == ERROR_IO_PENDING) {   // it stays on tx_in_progress
            buf->start_time = time_get_ms();
            tx_bufq_t* queue = &serial->tx_in_progress;
            queue->bytes += buf->write_size;
            list_add_tail(&queue->list, buf);
        } else {
            if (error == ERROR_INVALID_USER_BUFFER || error == ERROR_NOT_ENOUGH_MEMORY) {
                serial->stats.try_again++;
                result = 5;
            } else {
                serial->stats.failed_writes++;
                serial->stats.fail_error = error;
                serial->file = (void*)-1;
                result = 1;
            }
            CloseHandle(buf->o.hEvent);
            fast_free(buf);
        }
    }
    return result;
}
