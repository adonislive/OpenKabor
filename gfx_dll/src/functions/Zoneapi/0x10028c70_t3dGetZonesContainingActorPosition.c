/* 0x10028c70 t3dGetZonesContainingActorPosition: fills list with the zones of the region an actor is in. What list held before is gone;
   it has to be a list from t3dInitReferenceList 0x1001eff0. Gives 0, or -49858 for a sky region and when list can't grow because memory
   is short. */
#include "Zoneapi.h"

int __cdecl t3dGetZonesContainingActorPosition(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, ReferenceList* list)   /* 0x10028c70 */
{
    T3D_REGION* region;
    ReferenceList* zones;
    int result = 0;
    void** zone;
    void** end;

    region = WORLD_REGION(world, actor->location.regionNumber);
    t3dClearReferenceList(list);
    switch (region->dynamicInfo->type) {
    case 0x27:
    case 0x29:
        zones = &region->dynamicInfo->zones;
        break;
    default:
        goto failed;
    }
    for (zone = zones->references, end = zone + zones->numReferences; zone < end; zone++) {
        if (t3dAddReferenceToList(*zone, list)) {
            goto failed;
        }
    }
done:
    return result;
failed:
    result = -49858;
    goto done;
}
