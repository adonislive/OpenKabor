#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x00563340 serial_recv_from
// __cdecl, 4 args (s, packetBuffer, maxBufferSize, senderAddr)
// Source shape: loop 1 is the same as serial_destroy 0x00563250's.

extern "C" int __cdecl memcmp(const void*, const void*, unsigned int);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memcmp, memcpy)
#pragma intrinsic(memset)

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);                   // 0x005e3138 EnterCriticalSection
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);                   // 0x005e313c LeaveCriticalSection
extern "C" __declspec(dllimport) int __stdcall GetOverlappedResult(void*, void*, void*, int); // 0x005e31dc GetOverlappedResult
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();               // 0x005e314c GetLastError

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);   // 0x005e3214 CloseHandle import slot

// list_remove_head 0x00561e10 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// serial_rx_fill 0x00564940 (rdplib.h)
// serial_rx_peek 0x00564aa0 (rdplib.h)
// serial_rx_read 0x00564a10 (rdplib.h)

typedef int (__stdcall *CloseHandleFn)(void*);

#pragma optimize("t", on)
// 0x00563340 serial_recv_from
int __cdecl serial_recv_from(serial_t* s, char* packetBuffer, unsigned int maxBufferSize, sockaddr_com* senderAddr)
{
    int ovResult[2];
    unsigned char magicBuffer[20];
    unsigned char packet[0x218];   // label: a frame -- four header words (source port, destination port, size, checksum), then the data; rdplib.h has no struct for the header
    int result;

    ovResult[0] = -1;
    EnterCriticalSection(&s->lock);
    s_last_retire = time_get_ms() /* 0x00562fe0 */;

    tx_bufq_t* q = &s->tx_in_progress;
    serial_tx_buf_t* queueItemPtr;
    CloseHandleFn pClose = CloseHandle; // 0x005e3214
    unsigned int* pTotalBytes = &q->bytes;
    rdp_link_t* node;
    while (1) {
        node = q->list.head;
        if (node == 0) break;
        queueItemPtr = (serial_tx_buf_t*)node->item;
        if (queueItemPtr == 0) break;
        int ok = GetOverlappedResult(s->file,
                                     queueItemPtr->o,
                                     &ovResult[1], 0);
        if (ok != 0) {
            if ((unsigned int)ovResult[1] == queueItemPtr->write_size) {
                s->stats.complete_writes += 1;
            } else {
                s->stats.incomplete_writes += 1;
            }
            int n = (int)list_remove_head((list_t*)q);   // 0x00561e10
            *pTotalBytes -= ((serial_tx_buf_t*)n)->write_size;
            pClose((void*)queueItemPtr->o[4]);   // the OVERLAPPED's hEvent
            fast_free((void*)(queueItemPtr));
        } else {
            if (GetLastError() == 0x3e4) break;   // ERROR_IO_INCOMPLETE
            s->stats.failed_writes += 1;
            int n = (int)list_remove_head((list_t*)q);   // 0x00561e10
            *pTotalBytes -= ((serial_tx_buf_t*)n)->write_size;
            pClose((void*)queueItemPtr->o[4]);   // the OVERLAPPED's hEvent
            fast_free((void*)(queueItemPtr));
        }
    }

    int circBuf = (int)&s->serial_rx;
    serial_rx_fill((serial_rx_t*)(circBuf), s->file);   // 0x00564940

    while (1) {
        switch (s->rx_state) {
        case 0:   // hunting the sync cookie
            while (s->serial_rx.size >= 0x12) {
                serial_rx_peek((serial_rx_t*)(circBuf), magicBuffer, 0x12);   // 0x00564aa0
                int cmp = memcmp(magicBuffer, s_sync_cookie, 0x12);
                if (cmp == 0) {
                    serial_rx_read((serial_rx_t*)(circBuf), (void*)(0), (unsigned int)(int)(0x12));   // 0x00564a10
                    s->rx_state = 1;
                    break;
                }
                serial_rx_read((serial_rx_t*)(circBuf), (void*)(0), (unsigned int)(int)(1));   // 0x00564a10
                s->stats.bytes_discarded += 1;
            }
            if (s->rx_state == 0) goto fail;
            // fallthrough
        case 1:   // reading a frame
            if (s->serial_rx.size >= 8) {
                serial_rx_peek((serial_rx_t*)(circBuf), packet, 8);   // 0x00564aa0
                if ((unsigned short)*(unsigned int*)(packet + 4) > 0x218 ||
                    (*(unsigned short*)(packet + 2) != s->local_port &&
                     *(unsigned short*)(packet + 2) != 0)) {
                    s->rx_state = 0;
                    if ((unsigned short)*(unsigned int*)(packet + 4) > 0x218) {
                        s->stats.bad_header_size += 1;
                    } else {
                        s->stats.wrong_rdp += 1;
                    }
                    continue;
                }
                unsigned int bytesAvailable = ((unsigned int)*(unsigned short*)(packet + 4)) + 8;
                if (s->serial_rx.size >= bytesAvailable) {
                    serial_rx_peek((serial_rx_t*)(circBuf), packet, bytesAvailable);   // 0x00564aa0
                    unsigned int total = *(unsigned int*)(packet + 4) + 8;
                    unsigned short* wordPtr = (unsigned short*)packet;
                    unsigned int checksum = 0;
                    if ((unsigned short)total > 1) {
                        unsigned int wordCount = (unsigned short)total;
                        wordCount = wordCount >> 1;
                        do {
                            total = total + 0xfffe;
                            checksum = checksum + *wordPtr++;
                            wordCount = wordCount - 1;
                        } while (wordCount != 0);
                    }
                    if ((unsigned short)total == 1) {
                        checksum = checksum + *(unsigned char*)wordPtr;
                    }
                    int s1 = (checksum >> 0x10) + (checksum & 0xffff);
                    if ((unsigned short)~(((unsigned int)s1 >> 0x10) + s1) == 0) {
                        s->stats.bytes_accepted += (*(unsigned short*)(packet + 4)) + 0x1a;
                        serial_rx_read((serial_rx_t*)(circBuf), (void*)(0), (unsigned int)(int)((*(unsigned short*)(packet + 4)) + 8));   // 0x00564a10
                        result = *(unsigned short*)(packet + 4);
                        memcpy(packetBuffer, packet + 8, result);
                        memset(senderAddr, 0, 16);
                        senderAddr->scom_family = 'E';
                        senderAddr->scom_port = *(short*)packet;   // the frame's source port
                        s->rx_state = 0;
                        goto done;
                    }
                    s->stats.bad_checksum += 1;
                    s->rx_state = 0;
                    continue;
                }
            }
            goto fail;
        }
    }
fail:
    result = ovResult[0];
done:
    LeaveCriticalSection(&s->lock);
    return result;
}
