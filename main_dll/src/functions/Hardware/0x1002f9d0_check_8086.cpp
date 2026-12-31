#include "Hardware.h"
#include "Cpuid.h"

// 0x1002f9d0 -- 0 for an 8086, else 0xffff
unsigned short __cdecl check_8086()
{
    unsigned short result = 0xffff;

    CPU_CHECK_8086(result)
    return result;
}
