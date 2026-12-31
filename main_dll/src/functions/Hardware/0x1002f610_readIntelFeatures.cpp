#include "Hardware.h"
#include "Cpuid.h"

// 0x1002f610 -- sets bCMOV and bMMX from the feature bits of an Intel processor
void __cdecl readIntelFeatures()
{
    unsigned int features = 0;

    CPU_INTEL_FEATURES(features)
}
