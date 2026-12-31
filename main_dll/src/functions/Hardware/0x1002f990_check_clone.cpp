#include "Hardware.h"
#include "Cpuid.h"

// 0x1002f990 -- 1 for a processor that isn't Intel's, by what a division does to the zero flag. For processors without cpuid
unsigned short __cdecl check_clone()
{
    short result = 0;

    CPU_CLONE_CHECK(result)
    return result & 1;   // the macro leaves some of the processor's flags in the upper half
}
