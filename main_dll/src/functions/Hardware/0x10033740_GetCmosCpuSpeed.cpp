#include "Hardware.h"
#include <string.h>

// Intel's macro. It has no brackets around the whole, so the "> 0" after it belongs to its last part only
#define ABS_TICK(a, b) (b < a) ? b + 10 - a : b - a

// 0x10033740 -- compares the cycle counter with the clock chip for one second. Only for clocks below 0 or over MAXCLOCKS (0x100332e0), which the DLL
// never passes
FREQ_INFO __cdecl GetCmosCpuSpeed()
{
    unsigned int endLow, endHigh;
    unsigned int startLow, startHigh;
    unsigned int cyclesLow, cyclesHigh;
    FREQ_INFO speed;
    int first, last;
    HANDLE thread = GetCurrentThread();

    memset(&speed, 0, sizeof(speed));
    int priority = GetThreadPriority(thread);
    if (priority != THREAD_PRIORITY_ERROR_RETURN)
        SetThreadPriority(thread, priority + 1);

    first = GetCmosTick();
    do {
        last = GetCmosTick();
    } while (!(ABS_TICK(first, last) > 0));
    cpuTimeStamp(&startHigh, &startLow);
    first = last;
    do {
        last = GetCmosTick();
    } while (!(ABS_TICK(first, last) > 0));
    cpuTimeStamp(&endHigh, &endLow);
    if (priority != THREAD_PRIORITY_ERROR_RETURN)
        SetThreadPriority(thread, priority);

    diffTime64(startHigh, startLow, endHigh, endLow, &cyclesHigh, &cyclesLow);
    speed.in_cycles = cyclesLow;
    speed.raw_freq = cyclesLow / 100000;       // tenths of a MHz for now, to round with
    speed.norm_freq = cyclesLow / 1000000;
    unsigned int rest = speed.raw_freq - speed.norm_freq * 10;
    speed.raw_freq = speed.norm_freq;
    if (rest >= ROUND_THRESHOLD)
        speed.norm_freq++;
    speed.ex_ticks = (last - first) * 1000000;
    return speed;
}
