#include "Hardware.h"
#include "Cpuid.h"

// 0x1002fa70 -- 3 for a 386, else 0xffff
unsigned short __cdecl check_80386()
{
    unsigned short result = 0xffff;

    CPU_CHECK_386(result)
    return result;
}
