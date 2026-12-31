#include "Hardware.h"
#include "Cpuid.h"

// 0x1002f670 -- sets bMMX and bAMDK3D from AMD's own feature bits
void __cdecl readAMDFeatures()
{
    unsigned int features = 0;

    CPU_AMD_FEATURES(features)
}
