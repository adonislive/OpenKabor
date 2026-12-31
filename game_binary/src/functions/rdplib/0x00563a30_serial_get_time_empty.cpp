
// 0x00563a30 serial_get_time_empty

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

#pragma optimize("t", on)
// 0x00563a30
unsigned int __cdecl serial_get_time_empty(serial_t* cs)
{
    EnterCriticalSection(&cs->lock);
    unsigned int timeOffset = cs->tx_in_progress.bytes;
    if (timeOffset > 0) {
        int recordPtr;
        int t = (int)cs->tx_in_progress.list.head;
        if (t != 0) {
            recordPtr = (int)((rdp_link_t*)t)->item;
        } else {
            recordPtr = 0;
        }
        timeOffset = timeOffset - ((serial_tx_buf_t*)recordPtr)->write_size;
    }
    LeaveCriticalSection(&cs->lock);
    time_get_ms() /* 0x00562fe0 */;
    unsigned int currentTime = time_get_ms() /* 0x00562fe0 */;
    return currentTime + timeOffset * 9000 / 0xe100;
}
#pragma optimize("", on)
