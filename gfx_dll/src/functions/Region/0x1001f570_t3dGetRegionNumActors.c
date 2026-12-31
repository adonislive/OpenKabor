/* 0x1001f570 t3dGetRegionNumActors: how many actors touch a region; 0 for a sky region. */
#include "Region.h"

unsigned int __cdecl t3dGetRegionNumActors(T3D_REGION* region)   /* 0x1001f570 */
{
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;

    switch (contents->type) {
    case 0x27:
    case 0x29:
        return contents->numActors;
    }
    return 0;
}
