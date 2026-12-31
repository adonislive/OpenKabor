extern int g_0x0080a0ec; // best guess: EQReferenceCounter
#include "Interlocked.h"


typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION*);

struct CritSect {
    char pad0[0x18];
    int field_18;
    char active;

    CritSect* initializeCriticalSectionWithCounter();   // 0x00575850
};

#pragma optimize("t", on)
CritSect* CritSect::initializeCriticalSectionWithCounter()   // 0x00575850
{
    InitializeCriticalSection((CRITICAL_SECTION*)this);
    int zero;
    INTERLOCKED_INCREMENT_DIRECT(g_0x0080a0ec, zero);
    field_18 = 0;
    active = 1;
    return this;
}
#pragma optimize("", on)
