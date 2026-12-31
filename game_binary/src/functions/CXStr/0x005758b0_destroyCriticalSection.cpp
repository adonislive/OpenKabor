
// 0x005758b0 destroyCriticalSection
#include "Interlocked.h"

typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION*); // 0x005e3104 DeleteCriticalSection
extern int g_0x0080a0ec; // best guess: EQReferenceCounter

struct CritSect {
    char pad[0x1c];
    char active;
    void destroyCriticalSection();   // 0x005758b0
};

#pragma optimize("t", on)
void CritSect::destroyCriticalSection()   // 0x005758b0
{
    active = 0;
    DeleteCriticalSection((CRITICAL_SECTION*)this); // 0x005e3104
    int zero;
    INTERLOCKED_DECREMENT_DIRECT(g_0x0080a0ec, zero);
}
