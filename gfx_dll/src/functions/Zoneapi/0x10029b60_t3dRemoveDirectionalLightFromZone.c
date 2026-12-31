/* 0x10029b60 t3dRemoveDirectionalLightFromZone: a directional light no longer shines in a zone's regions. Gives 0, or -49858 when the
   list it works with can't grow because memory is short. It has the same mistake as t3dRemovePointLightFromZone 0x10029540: of two or
   more regions after the zone's last one the light only keeps the first in its list. Neither the DLL nor eqgame calls it. */
#include <string.h>
#include "Zoneapi.h"

int __cdecl t3dRemoveDirectionalLightFromZone(T3D_WORLD* world, WorldLight* light, Zone* zone)   /* 0x10029b60 */
{
    int result = 0;
    ReferenceList* list = &world->zoneReferenceList;
    T3D_REGION** entries;
    T3D_REGION** entriesEnd;
    T3D_REGION** out;
    T3D_REGION** regions;
    T3D_REGION** regionsEnd;
    T3D_REGION* region;
    T3D_REGIONDYNAMICINFO* contents;
    WorldLight** lights;
    WorldLight** lightsEnd;
    unsigned int* from;
    unsigned int* to;
    unsigned int* end;
    unsigned int count;

    t3dClearReferenceList(list);
    for (from = light->regionNumbers, end = from + light->numRegions; from < end; from++) {
        region = WORLD_REGION(world, *from);
        if (t3dAddReferenceToList(region, list) < 0)
            goto failed;
    }
    /* the regions that are in the zone go to the list's front, the numbers of the others stay with the light */
    out = entries = (T3D_REGION**)list->references;
    entriesEnd = entries + list->numReferences;
    to = from = light->regionNumbers;
    count = 0;
    light->numRegions = 0;
    for (regions = (T3D_REGION**)zone->regions.references, regionsEnd = regions + zone->regions.numReferences; regions < regionsEnd && entries < entriesEnd; ) {
        if (*regions == *entries) {
            *out++ = *entries++;
            regions++;
            count++;
            from++;
        } else if (*regions < *entries)
            regions++;
        else {
            *to = *from;
            entries++;
            from++;
            to++;
            light->numRegions++;
        }
    }
    /* from never moves on here, so the same number is written each time; the DLL does the same */
    for (; entries < entriesEnd; entries++) {
        *to++ = *from;
        light->numRegions++;
    }
    list->numReferences = count;
    for (entries = (T3D_REGION**)list->references, entriesEnd = entries + count; entries < entriesEnd; entries++) {
        region = *entries;
        contents = region->dynamicInfo;
        for (lights = contents->lights, lightsEnd = lights + contents->numLights; lights < lightsEnd; lights++) {
            if (*lights == light) {
                lightsEnd--;
                if (lights != lightsEnd)
                    memmove(lights, lights + 1, (lightsEnd - lights) * sizeof(*lights));
                contents->numLights--;
                break;
            }
        }
    }
done:
    return result;
failed:
    result = -49858;
    goto done;
}
