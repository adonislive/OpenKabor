#include "Hardware.h"
#include "Rdtsc.h"

// 0x1002f6d0 -- the low 32 bits of the processor's cycle counter
unsigned int __cdecl getCpuCycleCount()
{
    unsigned int cycles = 0;

    RDTSC_READ_LOW(cycles)
    return cycles;
}
