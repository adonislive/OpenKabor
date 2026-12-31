/* 0x10029ce0 t3dGetDirectionalLightsInfluencingZone: fills list with the directional lights that shine in one of a zone's regions, each
   once. Gives 0, or -49858 when list can't grow because memory is short. */
#include "Zoneapi.h"

int __cdecl t3dGetDirectionalLightsInfluencingZone(T3D_WORLD* world, Zone* zone, ReferenceList* list)   /* 0x10029ce0 */
{
    int result = 0;
    T3D_REGION** regions;
    T3D_REGION** regionsEnd;
    T3D_REGION* region;
    T3D_REGIONDYNAMICINFO* contents;
    WorldLight** lights;
    WorldLight** end;
    WorldLight* light;
    int position;

    t3dClearReferenceList(list);
    for (regions = (T3D_REGION**)zone->regions.references, regionsEnd = regions + zone->regions.numReferences; regions < regionsEnd; regions++) {
        region = *regions;
        contents = region->dynamicInfo;
        for (lights = contents->lights, end = lights + contents->numLights; lights < end; lights++) {
            light = *lights;
            if (light->type == 0x1f) {
                if (!t3dFindReferenceInSortedList(light, list, &position)) {
                    if (t3dInsertReferenceIntoList(light, list, position)) {
                        result = -49858;
                        goto done;
                    }
                }
            }
        }
    }
done:
    return result;
}
