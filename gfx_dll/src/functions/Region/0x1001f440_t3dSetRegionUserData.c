/* 0x1001f440 t3dSetRegionUserData: sets a region's user data, with which the DLL itself does nothing. Gives 0. */
#include "Region.h"

int __cdecl t3dSetRegionUserData(T3D_REGION* region, void* data)   /* 0x1001f440 */
{
    region->userData = data;
    return 0;
}
