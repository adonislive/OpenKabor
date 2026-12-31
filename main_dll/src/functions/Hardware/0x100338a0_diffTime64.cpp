#include "Hardware.h"
#include "Rdtsc.h"

// 0x100338a0 -- the second time minus the first, in 64 bits. Returns the low half
unsigned int __cdecl diffTime64(unsigned int startHigh, unsigned int startLow, unsigned int endHigh, unsigned int endLow, unsigned int *high,
                                unsigned int *low)
{
    unsigned int new_low, new_high;

    SUBTRACT_64(new_high, new_low, startHigh, startLow, endHigh, endLow)
    *low = new_low;
    *high = new_high;
    return *low;
}
