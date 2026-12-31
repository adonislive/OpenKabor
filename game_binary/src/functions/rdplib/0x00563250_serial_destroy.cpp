// COMPILE_FLAGS: /Og /Oy
// 0x00563250 serial_destroy
// Source shape: the same loop as serial_create 0x00563120's clean-up.

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
extern "C" __declspec(dllimport) int  __stdcall GetOverlappedResult(void*, void*, void*, int);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);

// list_remove_head 0x00561e10 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// serial_rx_destroy 0x00564920 (rdplib.h)
void __cdecl list_destroy(int);   // definer's C++ declaration; 0x005aac00

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);   // 0x005e3214 CloseHandle import slot

typedef int (__stdcall *CloseHandleFn)(void*);

// 0x00563250
void __cdecl serial_destroy(serial_t* serial)
{
    serial_t* s = serial;   // the parameter's slot then doubles as GetOverlappedResult's byte count
    EnterCriticalSection(&s->lock);
    s_last_retire = time_get_ms() /* 0x00562fe0 */;
    tx_bufq_t* q = &s->tx_in_progress;
    serial_tx_buf_t* queueItemPtr;
    CloseHandleFn pClose = CloseHandle; // 0x005e3214
    while (1) {
        if (q->list.head == 0) break;
        queueItemPtr = (serial_tx_buf_t*)q->list.head->item;
        if (queueItemPtr == 0) break;
        int ok = GetOverlappedResult(s->file,
                                     queueItemPtr->o,
                                     &serial, 1);
        if (ok != 0) {
            if ((int)serial == (int)queueItemPtr->write_size) {
                s->stats.complete_writes += 1;
            } else {
                s->stats.incomplete_writes += 1;
            }
            int n = (int)list_remove_head((list_t*)q);   // 0x00561e10
            q->bytes -= ((serial_tx_buf_t*)n)->write_size;
            pClose((void*)queueItemPtr->o[4]);   // the OVERLAPPED's hEvent
            fast_free((void*)(queueItemPtr));
        } else {
            if (GetLastError() == 0x3e4) break;   // ERROR_IO_INCOMPLETE
            s->stats.failed_writes += 1;
            int n = (int)list_remove_head((list_t*)q);   // 0x00561e10
            q->bytes -= ((serial_tx_buf_t*)n)->write_size;
            pClose((void*)queueItemPtr->o[4]);   // the OVERLAPPED's hEvent
            fast_free((void*)(queueItemPtr));
        }
    }
    serial_rx_destroy(&s->serial_rx);   // 0x00564920
    list_destroy((int)q);   // 0x005aac00; list_destroy
    LeaveCriticalSection(&s->lock);
    DeleteCriticalSection(&s->lock);
}
