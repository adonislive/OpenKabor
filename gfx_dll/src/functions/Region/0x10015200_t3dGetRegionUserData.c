/* 0x10015200 t3dGetRegionUserData: a region's user data. The DLL itself does nothing with it. s3dGetDMRGBTrackUpdateInterval has the same
   code; the linker kept one copy. */
#include "Region.h"

void* __cdecl t3dGetRegionUserData(T3D_REGION* region)   /* 0x10015200 */
{
    return region->userData;
}
