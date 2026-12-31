#include "Hardware.h"
#include "Cpuid.h"

// 0x1002fac0 -- the processor's family from cpuid. Sets clone_flag when the maker isn't Intel. Model and stepping are read, but not used.
// Mistake of the DLL: the same as in 0x1002f8e0, here in CPU_FAMILY_READ
unsigned short __cdecl check_IDProc()
{
    unsigned short family = 0xffff;
    unsigned char stepping = 0;
    unsigned char model = 0;
    char vendor[] = "------------";
    char intel[] = "GenuineIntel";

    CPU_VENDOR_TEXT(vendor)
    for (int i = 0; i < 12; i++) {
        if (vendor[i] != intel[i])
            clone_flag = 1;   // 0x1028cdc0
    }
    CPU_FAMILY_READ(family, model, stepping)
    return family;
}
