/* 0x10028e20 t3dIsWorldXYZContainedInZone: 1 when a place is in a region that belongs to a zone, else 0. */
#include "Zoneapi.h"

int __cdecl t3dIsWorldXYZContainedInZone(T3D_WORLD* world, T3D_XYZ* location, Zone* zone)   /* 0x10028e20 */
{
    int result = 1;
    T3D_REGION* region;
    ReferenceList* zones;
    int position;

    region = t3dGetRegionFromWorldAndXYZ(world, location);
    if (!region) {
        result = 0;
        goto done;
    }
    switch (region->dynamicInfo->type) {
    case 0x27:
    case 0x29:
        zones = &region->dynamicInfo->zones;
        break;
    default:
        goto failed;
    }
    if (t3dFindReferenceInSortedList(zone, zones, &position) != 1) {
        goto failed;
    }
done:
    return result;
failed:
    result = 0;
    goto done;
}
