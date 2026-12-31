/* 0x10029060 t3dIsActorTouchingZone: 1 when an actor is in one of a zone's regions or touches one, else 0. */
#include "Zoneapi.h"

int __cdecl t3dIsActorTouchingZone(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, Zone* zone)   /* 0x10029060 */
{
    ReferenceList* regions = &zone->regions;
    T3D_REGION* region;
    unsigned int* numbers;
    unsigned int* end;
    int position;

    region = WORLD_REGION(world, actor->location.regionNumber);
    if (t3dFindReferenceInSortedList(region, regions, &position) == 1)
        return 1;
    for (numbers = actor->otherRegionNumbers, end = numbers + actor->numOtherRegions; numbers < end; numbers++) {
        region = WORLD_REGION(world, *numbers);
        if (t3dFindReferenceInSortedList(region, regions, &position) == 1)
            return 1;
    }
    return 0;
}
