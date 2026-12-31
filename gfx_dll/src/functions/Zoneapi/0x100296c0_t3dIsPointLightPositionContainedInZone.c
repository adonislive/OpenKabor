/* 0x100296c0 t3dIsPointLightPositionContainedInZone: 1 when the place a point light is at lies in a region that belongs to a zone, else
   0. */
#include "Zoneapi.h"

int __cdecl t3dIsPointLightPositionContainedInZone(T3D_WORLD* world, WorldLight* light, Zone* zone)   /* 0x100296c0 */
{
    int result = 1;
    T3D_REGION* region;
    ReferenceList* zones;
    int position;

    region = t3dGetRegionFromWorldAndXYZ(world, &light->position);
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
