#include "Hardware.h"
#include <mmsystem.h>

// 0x1002f6f0 -- measures the processor's speed in MHz, which takes a second. The cycles are counted in 32 bits, so above about 4.3 GHz the result is
// far too small
int __cdecl measureCpuMhz()
{
    int first = timeGetTime();
    int start = timeGetTime();
    while (start - first <= 1)
        start = timeGetTime();

    unsigned int startCycles = getCpuCycleCount();
    while ((int)timeGetTime() - start <= 1002)
        ;
    return (getCpuCycleCount() - startCycles) / 1000000;
}
