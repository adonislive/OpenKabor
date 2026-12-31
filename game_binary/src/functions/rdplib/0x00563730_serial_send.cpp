#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x00563730 serial_send

// label: Win32's types, declared here because the build declares its Win32 calls itself (library_names.h) and
// includes no <windows.h>
typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
typedef struct _SECURITY_ATTRIBUTES SECURITY_ATTRIBUTES;
typedef void* HANDLE;
typedef unsigned long DWORD;
typedef int BOOL;

typedef struct _OVERLAPPED {
    DWORD  Internal;
    DWORD  InternalHigh;
    DWORD  Offset;
    DWORD  OffsetHigh;
    HANDLE hEvent;
} OVERLAPPED;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) BOOL __stdcall GetOverlappedResult(HANDLE, OVERLAPPED*, DWORD*, BOOL);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError(void);
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(SECURITY_ATTRIBUTES*, BOOL, BOOL, const char*);
extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE);

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
extern "C" void* __cdecl memset(void*, int, unsigned int);

// list_remove_head 0x00561e10 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// fast_malloc 0x005611b0 (rdplib.h)
// serial_tx_write 0x00563640 (rdplib.h)

#pragma optimize("t", on)
#pragma intrinsic(memcpy)
#pragma intrinsic(memset)

// 0x00563730
unsigned int __cdecl serial_send(serial_t* cs, iov_t* packetDataPtr, unsigned int packetSegmentCount, sockaddr_com* connectionInfo)
{
    serial_t* s = cs;
    serial_tx_buf_t* packetBuffer;
    int result;
    EnterCriticalSection((CRITICAL_SECTION*)&s->lock);
    s_last_retire = time_get_ms() /* 0x00562fe0 */;

    tx_bufq_t* q = &s->tx_in_progress;
    while (true) {
        rdp_link_t* node = q->list.head;
        if (node == 0) break;
        serial_tx_buf_t* item = (serial_tx_buf_t*)node->item;
        if (item == 0) break;

        DWORD bytesTransferred;
        BOOL ok = GetOverlappedResult((HANDLE)s->file, (OVERLAPPED*)item->o, &bytesTransferred, 0);
        if (ok) {
            if (bytesTransferred == item->write_size)
                s->stats.complete_writes++;
            else
                s->stats.incomplete_writes++;
            int deq = (int)list_remove_head((list_t*)q);   // 0x00561e10
            q->bytes -= ((serial_tx_buf_t*)deq)->write_size;
            CloseHandle((HANDLE)item->o[4]);   // the OVERLAPPED's hEvent
            fast_free((void*)(item));
        } else {
            if (GetLastError() == 0x3e4) break;   // ERROR_IO_INCOMPLETE
            s->stats.failed_writes++;
            int deq = (int)list_remove_head((list_t*)q);   // 0x00561e10
            q->bytes -= ((serial_tx_buf_t*)deq)->write_size;
            CloseHandle((HANDLE)item->o[4]);   // the OVERLAPPED's hEvent
            fast_free((void*)(item));
        }
    }

    int sum = 0;
    if (packetSegmentCount > 0) {
        int* p = (int*)&packetDataPtr->size;   // label: the walk points at each iov_t's size (the original's pointer)
        unsigned int n = packetSegmentCount;
        do {
            sum += *p;
            p += sizeof(iov_t) / sizeof(int);
            n--;
        } while (n != 0);
    }

    packetBuffer = (serial_tx_buf_t*)fast_malloc(sum + 0x46);   // 0x005611b0; the buffer header (0x2C), the frame header (0x1A), the data
    if (packetBuffer == 0) {
        result = 2;
    } else {
        OVERLAPPED* ov = (OVERLAPPED*)packetBuffer->o;
        memset(ov, 0, sizeof(OVERLAPPED));
        int event = (int)CreateEventA(0, 1, 0, 0);
        packetBuffer->o[4] = event;   // the OVERLAPPED's hEvent
        if (event == 0) {
            result = 3;
            fast_free((void*)packetBuffer);
        } else {
            char* header = (char*)(packetBuffer + 1);   // the frame follows the buffer header
            memcpy(header, s_sync_cookie, 0x12);
            header += 0x12;
            unsigned short* frame_header = (unsigned short*)header;   // label: the frame's four header words; rdplib.h has no struct for them
            int bufferOffset = 0x1a;
            frame_header[0] = s->local_port;   // source port
            frame_header[1] = (unsigned short)connectionInfo->scom_port;   // destination port
            frame_header[2] = (unsigned short)sum;   // size
            frame_header[3] = 0;   // checksum, filled in below

            if (packetSegmentCount > 0) {
                unsigned int* currentSegment = &packetDataPtr->size;   // label: the walk points at each iov_t's size (the original's pointer); its data pointer is the word before
                unsigned int n = packetSegmentCount;
                do {
                    memcpy((char*)(packetBuffer + 1) + bufferOffset, (const void*)currentSegment[-1], *currentSegment);
                    bufferOffset += *currentSegment;
                    currentSegment += sizeof(iov_t) / sizeof(unsigned int);
                    n--;
                } while (n != 0);
            }

            unsigned short nleft = (unsigned short)(sum + 8);
            unsigned int acc = 0;
            unsigned short* w = frame_header;
            while (nleft > 1) {
                acc += *w;
                w++;
                nleft -= 2;
            }
            if (nleft == 1) {
                acc += *(unsigned char*)w;
            }
            acc = (acc >> 0x10) + (acc & 0xffff);
            acc += (acc >> 0x10);
            frame_header[3] = (unsigned short)~acc;
            packetBuffer->write_size = sum + 0x1a;

            result = serial_tx_write(cs, packetBuffer);   // 0x00563640
        }
    }
    LeaveCriticalSection((CRITICAL_SECTION*)&s->lock);
    return result;
}

// Link-steering item, NOT recovered source: a never-called function that names CreateFileA, so the
// link resolves it at eqgame's place in its DLL's import order; /OPT:REF drops the function itself.
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned long, unsigned long, void*, unsigned long, unsigned long, void*);
void tu_context_00563730_1() { CreateFileA(0, 0, 0, 0, 0, 0, 0); }
