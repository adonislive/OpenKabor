#include "Hardware.h"
#include "Cpuid.h"

// 0x1002f850 -- 1 when the processor has cpuid. The same test as 0x1002f580, in Intel's form
unsigned short __cdecl wincpuidsupport()
{
    int supported = 1;

    CPU_CPUID_SUPPORT(supported)
    return supported;
}
