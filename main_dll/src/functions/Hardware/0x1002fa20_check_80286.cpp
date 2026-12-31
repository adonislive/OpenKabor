#include "Hardware.h"
#include "Cpuid.h"

// 0x1002fa20 -- 2 for a 286, else 0xffff
unsigned short __cdecl check_80286()
{
    unsigned short result = 0xffff;

    CPU_CHECK_286(result)
    return result;
}
