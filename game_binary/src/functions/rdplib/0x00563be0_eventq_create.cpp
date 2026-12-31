#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00563be0 eventq_create

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
// pqueue_create 0x005615c0 (rdplib.h)

// 0x00563be0
unsigned int eventq_create(eventq_t* arg, unsigned int size)   // callers pass eventq and size and test the result, size is unused here
{
    eventq_t* eq = arg;
    InitializeCriticalSection(&eq->lock);
    return pqueue_create(&eq->q, 1, ascending_timeout_data_cmp);   // 0x005615c0; 0x00563c10 ascending_timeout_data_cmp, by symbol
}
