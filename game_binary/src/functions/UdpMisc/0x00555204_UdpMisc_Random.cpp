#include "UdpMisc.h"   // UdpLibrary::UdpMisc (UDP)

// 0x00555204 UdpMisc::Random (Mac, PPC, 2003; our earlier name updateRandomSeed)
// Park-Miller PRNG variant with +123 offset
// Source shape: the result > 0 arm comes first, as the original's branches lie.

// 0x00555204
int UdpLibrary::UdpMisc::Random(int* seedPtr)
{
    int result = (*seedPtr % 127773) * 16807 - (*seedPtr / 127773) * 2836 + 123;
    int stored;
    if (result > 0)
        stored = result;
    else
        stored = result + 0x7fffffff;
    *seedPtr = stored;
    return stored;
}
