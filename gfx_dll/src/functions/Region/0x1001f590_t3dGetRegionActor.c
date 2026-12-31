/* 0x1001f590 t3dGetRegionActor: one of the actors that touch a region: index counts them from 0. 0 when there are not so many, and for a
   sky region. */
#include "Region.h"

T3D_ACTORINSTANCE* __cdecl t3dGetRegionActor(T3D_WORLD* world, T3D_REGION* region, unsigned int index)   /* 0x1001f590 */
{
    T3D_REGIONDYNAMICINFO* contents = region->dynamicInfo;

    switch (contents->type) {
    case 0x27:
    case 0x29:
        if (index >= contents->numActors)
            return 0;
        return ((T3D_ACTORINSTANCE**)world->actorInstanceList)[contents->actorNumbers[index]];
    }
    return 0;
}
