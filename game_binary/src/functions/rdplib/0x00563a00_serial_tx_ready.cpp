#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

// 0x00563a00
unsigned int __cdecl serial_tx_ready(serial_t* cs)   // ready while fewer than two writes are in progress
{
    EnterCriticalSection(&cs->lock);
    unsigned int state = cs->tx_in_progress.list.size;
    LeaveCriticalSection(&cs->lock);
    return state < 2;
}
