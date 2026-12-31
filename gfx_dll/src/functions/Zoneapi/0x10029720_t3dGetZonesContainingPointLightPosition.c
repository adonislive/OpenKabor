/* 0x10029720 t3dGetZonesContainingPointLightPosition: fills list with the zones of the region a point light is in. When there is no
   region it tries 5 higher. The DLL's own mistake: that moves the light itself, without finding anew where it shines. Gives 0, or -49858
   when there is none either (list is then as it was), for a sky region and when list can't grow because memory is short. */
#include "Zoneapi.h"

int __cdecl t3dGetZonesContainingPointLightPosition(T3D_WORLD* world, WorldLight* light, ReferenceList* list)   /* 0x10029720 */
{
    T3D_XYZ* location = &light->position;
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
            goto failed;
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
