#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005639e0 serial_get_time_next_recv
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
// 0x005639e0
unsigned int __cdecl serial_get_time_next_recv(serial_t* cs) {
    EnterCriticalSection(&cs->lock);
    int info = cs->time_next_recv;
    LeaveCriticalSection(&cs->lock);
    return info;
}
