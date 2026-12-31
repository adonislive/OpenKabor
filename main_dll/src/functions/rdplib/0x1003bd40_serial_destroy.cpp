#include "rdplib.h"

// 0x1003bd40 serial_destroy (the Mac client's name) -- waits for the writes that are still going on and frees everything. The file isn't closed
void __cdecl serial_destroy(serial_t* serial)
{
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
            queue->bytes -= ((serial_tx_buf_t*)list_remove_head(&queue->list))->write_size;
            CloseHandle(buf->o.hEvent);
            fast_free(buf);
        } else {
            if (GetLastError() == ERROR_IO_INCOMPLETE)
                break;
            serial->stats.failed_writes++;
            queue->bytes -= ((serial_tx_buf_t*)list_remove_head(&queue->list))->write_size;
            CloseHandle(buf->o.hEvent);
            fast_free(buf);
        }
    }
    pqueue_destroy((pqueue_t*)&serial->serial_rx);         // 0x1003a320, the same code as serial_rx_destroy
    list_destroy(&queue->list);
    LeaveCriticalSection(&serial->lock);
    DeleteCriticalSection(&serial->lock);
}
