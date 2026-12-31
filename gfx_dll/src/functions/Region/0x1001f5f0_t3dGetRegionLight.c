/* 0x1001f5f0 t3dGetRegionLight: one of the lights that shine in a region: index counts them from 0, the directional ones first. 0 when
   there are not so many, and for a sky region. */
#include "Region.h"

WorldLight* __cdecl t3dGetRegionLight(T3D_REGION* region, unsigned int index)   /* 0x1001f5f0 */
{
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;

    switch (contents->type) {
    case 0x27:
    case 0x29:
        if (index >= contents->numLights)
            return 0;
        return contents->lights[index];
    }
    return 0;
}
