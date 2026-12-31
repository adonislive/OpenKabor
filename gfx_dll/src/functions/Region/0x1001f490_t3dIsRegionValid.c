/* 0x1001f490 t3dIsRegionValid: 1 when this is a region (type 0x19) whose parts belong together, else 0. In a sky region (renderInfo of
   type 0x28) collisionInfo and dynamicInfo are of type 0; in any other (0x25) collisionInfo is of type 0x26 and dynamicInfo of type 0x27
   or 0x29. It refuses a region only when both are of a wrong type, so one wrong part passes: the DLL's own mistake. region may be 0, its
   three parts may not. */
#include "Region.h"

int __cdecl t3dIsRegionValid(T3D_REGION* region)   /* 0x1001f490 */
{
    int valid = 1;

    if (!region || region->type != 0x19)
        valid = 0;
    else if (region->renderInfo->type == 0x28) {
        if (region->collisionInfo->type != 0 && region->dynamicInfo->type != 0)
            valid = 0;
    } else if (region->renderInfo->type == 0x25) {
        if (region->collisionInfo->type != 0x26 && region->dynamicInfo->type != 0x27 && region->dynamicInfo->type != 0x29)
            valid = 0;
    } else
        valid = 0;
    return valid;
}
