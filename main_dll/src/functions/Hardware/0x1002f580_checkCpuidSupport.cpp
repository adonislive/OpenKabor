#include "Hardware.h"
#include "Cpuid.h"

// 0x1002f580 -- not 0 when the processor has the cpuid instruction. Keeps the answer in hasCpuid
int __cdecl checkCpuidSupport()
{
    CPU_CPUID_CHECK   // 0x1028cdb8
    return hasCpuid;   // 0x1028cdb8
}
