#include "Hardware.h"
#include "Cpuid.h"

// 0x1002f8e0 -- the processor's feature bits, 0 without cpuid. Sets clone_flag when the maker isn't Intel. Mistake of the DLL: the test in
// CPU_FEATURE_BITS is for the highest number that cpuid takes, which was in eax, but the loop before it leaves 12 there, so the test always passes
unsigned int __cdecl wincpufeatures()
{
    unsigned int features = 0;
    char vendor[] = "------------";
    char intel[] = "GenuineIntel";

    if (wincpuidsupport()) {
        CPU_VENDOR_TEXT(vendor)
        for (int i = 0; i < 12; i++) {
            if (vendor[i] != intel[i])
                clone_flag = 1;   // 0x1028cdc0
        }
        CPU_FEATURE_BITS(features)
    }
    return features;
}
