/* 0x10028dd0 t3dIsActorPositionContainedInZone: 1 when the region an actor is in belongs to a zone, else 0. Regions that he only touches
   do not count, as they do for t3dIsActorTouchingZone 0x10029060. */
#include "Zoneapi.h"

int __cdecl t3dIsActorPositionContainedInZone(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, Zone* zone)   /* 0x10028dd0 */
{
    int result = 0;
    T3D_REGION* region;
    ReferenceList* zones;
    int position;

    region = WORLD_REGION(world, actor->location.regionNumber);
    switch (region->dynamicInfo->type) {
    case 0x27:
    case 0x29:
        zones = &region->dynamicInfo->zones;
        break;
    default:
        goto done;
    }
    if (t3dFindReferenceInSortedList(zone, zones, &position) == 1)
        result = 1;
done:
    return result;
}
