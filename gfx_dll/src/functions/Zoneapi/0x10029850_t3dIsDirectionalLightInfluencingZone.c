/* 0x10029850 t3dIsDirectionalLightInfluencingZone: 1 when a directional light shines in one of a zone's regions, else 0.
   t3dIsPointLightInfluencingZone has the same code; the linker kept one copy. */
#include "Zoneapi.h"

int __cdecl t3dIsDirectionalLightInfluencingZone(T3D_WORLD* world, WorldLight* light, Zone* zone)   /* 0x10029850 */
{
    int result = 0;
    ReferenceList* regions;
    unsigned int* numbers;
    unsigned int* end;
    T3D_REGION* region;
    int position;

    numbers = light->regionNumbers;
    end = numbers + light->numRegions;
    regions = &zone->regions;
    for (; numbers < end; numbers++) {
        region = WORLD_REGION(world, *numbers);
        if (t3dFindReferenceInSortedList(region, regions, &position) == 1) {
            result = 1;
            break;
        }
    }
    return result;
}
