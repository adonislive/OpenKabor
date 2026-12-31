#include "Hardware.h"
#include <string.h>
#include <stdlib.h>
#include "Rdtsc.h"

// 0x100334c0 -- compares the cycle counter with Windows' performance counter until three speeds in a row agree, at most MAX_TRIES times. Mistake of the DLL:
// as in 0x100333e0, ticks is never rounded up; no harm, because the result is worked out from the sums
FREQ_INFO __cdecl GetRDTSCCpuSpeed()
{
    FREQ_INFO speed;
    LARGE_INTEGER frequency, start, end;   // frequency: how much Windows' counter counts in a second
    unsigned int freq = 0, freq2 = 0, freq3 = 0;   // the last three speeds in MHz, freq the newest
    unsigned int total;
    int tries = 0;
    unsigned int total_cycles = 0, cycles;
    unsigned int stamp0, stamp1;
    unsigned int total_ticks = 0, ticks;
    HANDLE thread = GetCurrentThread();

    memset(&speed, 0, sizeof(speed));
    if (!QueryPerformanceFrequency(&frequency))
        return speed;
    do {
        tries++;
        freq3 = freq2;
        freq2 = freq;
        QueryPerformanceCounter(&start);
        end.LowPart = start.LowPart;   // in halves, here and below: with end = start the bytes differ
        end.HighPart = start.HighPart;
        int priority = GetThreadPriority(thread);
        if (priority != THREAD_PRIORITY_ERROR_RETURN)
            SetThreadPriority(thread, THREAD_PRIORITY_TIME_CRITICAL);
        while (end.LowPart - start.LowPart < 50) {
            QueryPerformanceCounter(&end);
            RDTSC_READ_LOW(stamp0)
        }
        start.LowPart = end.LowPart;
        start.HighPart = end.HighPart;
        while (end.LowPart - start.LowPart < 1000) {
            QueryPerformanceCounter(&end);
            RDTSC_READ_LOW(stamp1)
        }
        if (priority != THREAD_PRIORITY_ERROR_RETURN)
            SetThreadPriority(thread, priority);
        cycles = stamp1 - stamp0;
        ticks = (end.LowPart - start.LowPart) * 100000 / (frequency.LowPart / 10);   // microseconds
        total_ticks += ticks;
        total_cycles += cycles;
        if (ticks % frequency.LowPart > frequency.LowPart / 2)
            ticks++;
        freq = cycles / ticks;
        if (cycles % ticks > ticks / 2)
            freq++;
        total = freq + freq2 + freq3;
    } while (tries < 3 || (tries < MAX_TRIES && (abs(3 * freq - total) > 3 * TOLERANCE || abs(3 * freq2 - total) > 3 * TOLERANCE
                                               || abs(3 * freq3 - total) > 3 * TOLERANCE)));

    unsigned int tenths = total_cycles * 10 / total_ticks;   // the average in tenths of a MHz
    unsigned int hundredths = total_cycles * 100 / total_ticks;
    if (hundredths - tenths * 10 >= ROUND_THRESHOLD)
        tenths++;
    speed.raw_freq = total_cycles / total_ticks;
    speed.norm_freq = speed.raw_freq;
    if (tenths - speed.raw_freq * 10 >= ROUND_THRESHOLD)
        speed.norm_freq++;
    speed.ex_ticks = total_ticks;
    speed.in_cycles = total_cycles;
    return speed;
}