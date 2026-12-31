/* 0x1001f5d0 t3dGetRegionNumLights: how many lights shine in a region, directional ones and point lights together; 0 for a sky region. */
#include "Region.h"

unsigned int __cdecl t3dGetRegionNumLights(T3D_REGION* region)   /* 0x1001f5d0 */
{
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;

    switch (contents->type) {
    case 0x27:
    case 0x29:
        return contents->numLights;
    }
    return 0;
}
