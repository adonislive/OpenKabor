#include "Hardware.h"
#include "Rdtsc.h"

// 0x10033710 -- the processor's cycle counter, in two halves
void __cdecl cpuTimeStamp(unsigned int *high, unsigned int *low)
{
    unsigned int now_high = 0;
    unsigned int now_low = 0;

    RDTSC_READ_BOTH(now_high, now_low)
    *high = now_high;
    *low = now_low;
}
