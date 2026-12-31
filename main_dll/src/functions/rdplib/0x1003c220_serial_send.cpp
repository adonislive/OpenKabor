#include "rdplib.h"

// 0x1003c220 serial_send (the Mac client's name) -- frees the writes that are done and sends a frame: s_sync_cookie, the ports, the size, a checksum,
// then the pieces. Returns 0, 2 without memory, 3 without an event, or serial_tx_write's error
unsigned int __cdecl serial_send(serial_t* serial, iov_t* iov, unsigned int count, sockaddr_com* to)
{
    unsigned int result;

    EnterCriticalSection(&serial->lock);
    s_last_retire = time_get_ms();   // 0x102a5ce4
    tx_bufq_t* queue = &serial->tx_in_progress;
    serial_tx_buf_t* buf;
    while ((buf = (serial_tx_buf_t*)list_peek_head(&queue->list)) != 0) {
        unsigned long written;
        if (GetOverlappedResult(serial->file, &buf->o, &written, 0)) {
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
    int sum = 0;
    unsigned int i;
    for (i = 0; i < count; i++)
        sum += iov[i].size;
    serial_tx_buf_t* packet = (serial_tx_buf_t*)fast_malloc(sum + sizeof(serial_tx_buf_t) + sizeof(s_sync_cookie) + 8);   // 8: the four words
    if (packet == 0) {
        result = 2;
    } else {
        memset(&packet->o, 0, sizeof(OVERLAPPED));
        packet->o.hEvent = CreateEventA(0, 1, 0, 0);
        if (packet->o.hEvent == 0) {
            result = 3;
            fast_free(packet);
        } else {
            char* header = (char*)(packet + 1);   // the frame follows the buffer header
            memcpy(header, s_sync_cookie, sizeof(s_sync_cookie));   // 0x10051524
            header += sizeof(s_sync_cookie);
            unsigned short* frame = (unsigned short*)header;   // the frame's four header words
            int offset = sizeof(s_sync_cookie) + 8;
            frame[0] = serial->local_port;               // source port
            frame[1] = to->scom_port;               // destination port
            frame[2] = (unsigned short)sum;         // size
            frame[3] = 0;                           // checksum, filled in below
            for (i = 0; i < count; i++) {
                memcpy((char*)(packet + 1) + offset, iov[i].data, iov[i].size);
                offset += iov[i].size;
            }
            unsigned short left = (unsigned short)(sum + 8);
            unsigned int checksum = 0;
            unsigned short* word = frame;
            while (left > 1) {
                checksum += *word++;
                left -= 2;
            }
            if (left == 1)
                checksum += *(unsigned char*)word;
            checksum = (checksum >> 16) + (checksum & 0xffff);
            checksum += checksum >> 16;
            frame[3] = (unsigned short)~checksum;
            packet->write_size = sum + sizeof(s_sync_cookie) + 8;
            result = serial_tx_write(serial, packet);
        }
    }
    LeaveCriticalSection(&serial->lock);
    return result;
}
