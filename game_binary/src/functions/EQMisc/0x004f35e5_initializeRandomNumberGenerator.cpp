// 0x004f35e5 initializeRandomNumberGenerator
// Real C++ replacement for inline asm stub

typedef union _LARGE_INTEGER {
    struct {
        unsigned long LowPart;
        long HighPart;
    };
    __int64 QuadPart;
} LARGE_INTEGER;

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(LARGE_INTEGER*);  // 0x005e3140 QueryPerformanceCounter (IAT)

#include "EQMisc.h"   // EqGetTime 0x004f35e0

// 0x004f35e5 initializeRandomNumberGenerator
extern "C" void __cdecl initializeRandomNumberGenerator()   // 0x004f35e5
{
    LARGE_INTEGER pc;
    int seedValue = QueryPerformanceCounter(&pc) ? pc.LowPart : EqGetTime(); // 0x005e3140
    g_RandIndex1 = 0;
    g_RandTable[0] = seedValue & 0x3fffffff;
    g_RandIndex2 = 0x1f;
    g_RandTable[1] = 1;

    for (int i = 0; i < 53; i++)
        g_RandTable[i + 2] = (g_RandTable[i + 1] + g_RandTable[i]) & 0x3fffffff;

    int rand = RandNbr();
    int rem = rand % 0x60 + 5;
    if (rem > 0) {
        int count = rem;
        do {
            RandNbr();
        } while (--count);
    }
}
