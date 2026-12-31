#include "Hardware.h"
#include <string.h>
#include "Rdtsc.h"

// 0x100333e0 -- times ITERATIONS bsf instructions, which take this many cycles together, SAMPLINGS times, and works the speed out from the shortest
// time. For processors without a cycle counter. Mistake of the DLL: the test for rounding ticks up looks at the microseconds, not at what the division
// left over, so they are always rounded down; no harm, because that is less than one microsecond of more than a thousand
FREQ_INFO __cdecl GetBSFCpuSpeed(unsigned int cycles)
{
    FREQ_INFO speed;
    LARGE_INTEGER frequency, start, end;   // frequency: how much Windows' counter counts in a second
    unsigned int current;
    unsigned int lowest = 0xffffffff;

    memset(&speed, 0, sizeof(speed));
    if (!QueryPerformanceFrequency(&frequency))
        return speed;
    for (int i = 0; i < SAMPLINGS; i++) {
        QueryPerformanceCounter(&start);
        BSF_LOOP
        QueryPerformanceCounter(&end);
        current = end.LowPart - start.LowPart;
        if (current < lowest)
            lowest = current;
    }
    unsigned int ticks = lowest * 100000 / (frequency.LowPart / 10);   // microseconds
    if (ticks % frequency.LowPart > frequency.LowPart / 2)
        ticks++;
    unsigned int freq = cycles / ticks;   // MHz
    speed.raw_freq = freq;
    if (cycles % ticks > ticks / 2)
        freq++;
    speed.norm_freq = freq;
    speed.in_cycles = cycles;
    speed.ex_ticks = ticks;
    return speed;
}
