/* 0x100290e0 t3dGetZonesTouchedByActor: fills list with the zones of the region an actor is in and of the regions he touches, each zone
   once. Gives 0, or -49858 when list can't grow because memory is short. The DLL's own mistake: it does not test for a sky region, whose
   dynamicInfo is the empty object; for an actor in one it takes what stands behind that for the list of zones. */
#include "Zoneapi.h"

int __cdecl t3dGetZonesTouchedByActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, ReferenceList* list)   /* 0x100290e0 */
{
    int result = 0;
    T3D_REGION* region;
    T3D_REGIONDYNAMICINFO* contents;
    void** zones;
    void** zonesEnd;
    void* zone;
    unsigned int* numbers;
    unsigned int* end;
    int position;

    t3dClearReferenceList(list);
    region = WORLD_REGION(world, actor->location.regionNumber);
    contents = region->dynamicInfo;
    for (zones = contents->zones.references, zonesEnd = zones + contents->zones.numReferences; zones < zonesEnd; zones++) {
        zone = *zones;
        if (!t3dFindReferenceInSortedList(zone, list, &position)) {
            if (t3dInsertReferenceIntoList(zone, list, position))
                goto failed;
        }
    }
    for (numbers = actor->otherRegionNumbers, end = numbers + actor->numOtherRegions; numbers < end; numbers++) {
        region = WORLD_REGION(world, *numbers);
        contents = region->dynamicInfo;
        for (zones = contents->zones.references, zonesEnd = zones + contents->zones.numReferences; zones < zonesEnd; zones++) {
            zone = *zones;
            if (!t3dFindReferenceInSortedList(zone, list, &position)) {
                if (t3dInsertReferenceIntoList(zone, list, position))
                    goto failed;
            }
        }
    }
done:
    return result;
failed:
    result = -49858;
    goto done;
}
