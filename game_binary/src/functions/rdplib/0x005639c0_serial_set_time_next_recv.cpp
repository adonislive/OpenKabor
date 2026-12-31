#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005639c0 serial_set_time_next_recv
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

// 0x005639c0
void __cdecl serial_set_time_next_recv(serial_t* cs, unsigned int timestamp)
{
    EnterCriticalSection(&cs->lock);
    cs->time_next_recv = timestamp;
    LeaveCriticalSection(&cs->lock);
}
