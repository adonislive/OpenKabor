#include "rdplib.h"

// 0x1003be30 serial_recv_from (the Mac client's name) -- frees the writes that are done, reads what has come over the line and takes the next frame for
// this port, or for port 0, out of it. Returns the size of its data, or -1 when there is none. maxBufferSize isn't used. Mistake of the DLL: packet has
// no room for the 8 bytes of header when a frame has more than 0x210 bytes of data
int __cdecl serial_recv_from(serial_t* serial, char* packetBuffer, unsigned int maxBufferSize, sockaddr_com* senderAddr)
{
    int result = -1;
    unsigned long written;
    unsigned char magicBuffer[20];
    unsigned char packet[RDP_RECEIVE_SIZE];   // a frame: four header words (source port, destination port, size, checksum), then the data

    EnterCriticalSection(&serial->lock);
    s_last_retire = time_get_ms();   // 0x102a5ce4
    tx_bufq_t* queue = &serial->tx_in_progress;
    serial_tx_buf_t* buf;
    while ((buf = (serial_tx_buf_t*)list_peek_head(&queue->list)) != 0) {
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
    serial_rx_t* rx = &serial->serial_rx;
    serial_rx_fill(rx, serial->file);
    while (1) {
        switch (serial->rx_state) {
        case 0:   // looking for s_sync_cookie
            while (serial->serial_rx.size >= sizeof(s_sync_cookie)) {
                serial_rx_peek(rx, magicBuffer, sizeof(s_sync_cookie));
                int cmp = memcmp(magicBuffer, s_sync_cookie, sizeof(s_sync_cookie));   // 0x10051524
                if (cmp == 0) {
                    serial_rx_read(rx, 0, sizeof(s_sync_cookie));
                    serial->rx_state = 1;
                    break;
                }
                serial_rx_read(rx, 0, 1);
                serial->stats.bytes_discarded++;
            }
            if (serial->rx_state == 0)
                goto unlock;
            // fall through
        case 1:   // reading a frame
            if (serial->serial_rx.size >= 8) {   // the four header words; the size stands at packet + 4
                serial_rx_peek(rx, packet, 8);
                if (*(unsigned short*)(packet + 4) > RDP_RECEIVE_SIZE ||
                    (*(unsigned short*)(packet + 2) != serial->local_port && *(unsigned short*)(packet + 2) != 0)) {
                    serial->rx_state = 0;
                    if (*(unsigned short*)(packet + 4) > RDP_RECEIVE_SIZE)
                        serial->stats.bad_header_size++;
                    else
                        serial->stats.wrong_rdp++;
                    continue;
                }
                unsigned int frameSize = *(unsigned short*)(packet + 4) + 8;
                if (serial->serial_rx.size >= frameSize) {
                    serial_rx_peek(rx, packet, frameSize);
                    unsigned short left = *(unsigned short*)(packet + 4) + 8;
                    unsigned int checksum = 0;
                    unsigned short* word = (unsigned short*)packet;
                    while (left > 1) {
                        checksum += *word++;
                        left -= 2;
                    }
                    if (left == 1)
                        checksum += *(unsigned char*)word;
                    checksum = (checksum >> 16) + (checksum & 0xffff);
                    checksum += checksum >> 16;
                    if ((unsigned short)~checksum == 0) {
                        serial->stats.bytes_accepted += *(unsigned short*)(packet + 4) + sizeof(s_sync_cookie) + 8;
                        serial_rx_read(rx, 0, *(unsigned short*)(packet + 4) + 8);
                        result = *(unsigned short*)(packet + 4);
                        memcpy(packetBuffer, packet + 8, result);
                        memset(senderAddr, 0, sizeof(sockaddr_com));
                        senderAddr->scom_family = AF_COMPORT;
                        senderAddr->scom_port = *(short*)packet;   // the frame's source port
                        serial->rx_state = 0;
                        goto unlock;
                    }
                    serial->stats.bad_checksum++;
                    serial->rx_state = 0;
                    continue;
                }
            }
            goto unlock;
        }
    }
unlock:
    LeaveCriticalSection(&serial->lock);
    return result;
}
