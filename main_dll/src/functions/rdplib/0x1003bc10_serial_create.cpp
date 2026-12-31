#include "rdplib.h"

// 0x1003bc10 serial_create (the Mac client's name) -- sets up the serial line with its number, port, and a ring of 0x1f40 bytes. Returns 0, or 2 without
// memory; then it does what serial_destroy does
unsigned int __cdecl serial_create(serial_t* serial, unsigned short port)
{
    InitializeCriticalSection(&serial->lock);
    serial->local_port = port;
    unsigned int result = serial_rx_create(&serial->serial_rx, 0x1f40);
    if (result != 0) {   // does what serial_destroy does
        EnterCriticalSection(&serial->lock);
        s_last_retire = time_get_ms();   // 0x102a5ce4
        tx_bufq_t* queue = &serial->tx_in_progress;
        serial_tx_buf_t* buf;
        unsigned long written;
        while ((buf = (serial_tx_buf_t*)list_peek_head(&queue->list)) != 0) {
            if (GetOverlappedResult(serial->file, &buf->o, &written, 1)) {
                if (written == buf->write_size)
                    serial->stats.complete_writes++;
                else
                    serial->stats.incomplete_writes++;
                serial_tx_buf_t* removed = (serial_tx_buf_t*)list_remove_head(&queue->list);
                queue->bytes -= removed->write_size;
                CloseHandle(buf->o.hEvent);
                fast_free(buf);
            } else {
                if (GetLastError() == ERROR_IO_INCOMPLETE)
                    break;
                serial->stats.failed_writes++;
                serial_tx_buf_t* removed = (serial_tx_buf_t*)list_remove_head(&queue->list);
                queue->bytes -= removed->write_size;
                CloseHandle(buf->o.hEvent);
                fast_free(buf);
            }
        }
        pqueue_destroy((pqueue_t*)&serial->serial_rx);         // 0x1003a320, the same code as serial_rx_destroy
        list_destroy(&queue->list);
        LeaveCriticalSection(&serial->lock);
        DeleteCriticalSection(&serial->lock);
    }
    return result;
}
