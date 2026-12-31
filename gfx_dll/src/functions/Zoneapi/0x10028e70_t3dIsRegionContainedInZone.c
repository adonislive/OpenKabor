/* 0x10028e70 t3dIsRegionContainedInZone: 1 when a region belongs to a zone, else 0. */
#include "Zoneapi.h"

int __cdecl t3dIsRegionContainedInZone(T3D_WORLD* world, T3D_REGION* region, Zone* zone)   /* 0x10028e70 */
{
    int result = 0;
    ReferenceList* zones;
    int position;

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
