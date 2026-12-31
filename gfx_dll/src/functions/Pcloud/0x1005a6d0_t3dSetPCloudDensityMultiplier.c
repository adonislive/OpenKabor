// COMPILE_FLAGS: /O2
/* 0x1005a6d0 t3dSetPCloudDensityMultiplier: sets how many particles a cloud may have and how fast they come, as a part of what its definition
   says (1.0: all of it). It counts for the clouds made from now on, and for those with flag 0x40000 from their next drawing. Gives 0.
   The DLL's own mistake: a cloud has room for the definition's number only, so with more than 1.0 it writes in front of that room. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudDensityMultiplier(float multiplier)
{
    if (g_fPCloudDensityMultiplier != multiplier)
        g_fPCloudDensityMultiplier = multiplier;
    return 0;
}
