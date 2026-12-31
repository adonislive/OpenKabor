#include "Hardware.h"
#include "Cpuid.h"

// 0x1002f5a0 -- the processor's maker, a CPUMAKER_ word
int __cdecl identifyCpuMaker()
{
    int maker = CPUMAKER_OTHER;

    CPU_VENDOR_READ(maker)
    return maker;
}
