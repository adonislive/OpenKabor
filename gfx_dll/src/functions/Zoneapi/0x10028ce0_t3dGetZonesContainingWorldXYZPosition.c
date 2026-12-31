/* 0x10028ce0 t3dGetZonesContainingWorldXYZPosition: fills list with the zones of the region a place is in. When there is no region it
   tries 5 higher. The DLL's own mistake: that changes the caller's location too. Gives 0, or -49858 when there is none either (list is
   then as it was), for a sky region and when list can't grow because memory is short. */
#include "Zoneapi.h"

int __cdecl t3dGetZonesContainingWorldXYZPosition(T3D_WORLD* world, T3D_XYZ* location, ReferenceList* list)   /* 0x10028ce0 */
{
    T3D_REGION* region;
    ReferenceList* zones;
    int result = 0;
    void** zone;
    void** end;

    region = t3dGetRegionFromWorldAndXYZ(world, location);
    if (!region) {
        location->z += 5.0f;
        region = t3dGetRegionFromWorldAndXYZ(world, location);
        if (!region) {
            result = -49858;
            goto done;
        }
    }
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
