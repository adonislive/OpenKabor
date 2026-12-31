/* 0x100297b0 t3dGetPointLightsPositionedInZone: fills list with the point lights that are in one of a zone's regions, by going through
   all of the world's. Gives 0, or -49858 when list can't grow because memory is short. */
#include "Zoneapi.h"

int __cdecl t3dGetPointLightsPositionedInZone(T3D_WORLD* world, Zone* zone, ReferenceList* list)   /* 0x100297b0 */
{
    int result = 0;
    ReferenceList* regions = &zone->regions;
    WorldLight** lights;
    WorldLight** end;
    WorldLight* light;
    T3D_REGION* region;
    int position;

    t3dClearReferenceList(list);
    for (lights = (WorldLight**)world->pointLightList, end = lights + world->maxPointLights; lights < end; lights++) {
        light = *lights;
        if ((unsigned int)light > world->maxPointLights) {
            region = t3dGetRegionFromWorldAndXYZ(world, &light->position);
            if (region) {
                if (t3dFindReferenceInSortedList(region, regions, &position) == 1) {
                    if (t3dAddReferenceToList(light, list)) {
                        result = -49858;
                        break;
                    }
                }
            }
        }
    }
    return result;
}
