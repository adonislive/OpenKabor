/* 0x10029540 t3dRemovePointLightFromZone: a point light no longer shines in a zone's regions; only for one whose regions are fixed (flag
   0x40000000). Gives 0, or -49858 for another light and when the list it works with can't grow because memory is short. When the light
   also shines in two or more regions that come after the zone's last one, its list of regions gets the first of them for each: the DLL's
   own mistake (the loop below). The others still have the light but it does not know them any more, and once it is destroyed they point
   to freed memory. Like t3dAddPointLightToZone 0x10029330 it counts on the light's region numbers being in rising order; where they are
   not, the light can stay in some of the zone's regions. Neither the DLL nor eqgame calls it. */
#include <string.h>
#include "Zoneapi.h"

int __cdecl t3dRemovePointLightFromZone(T3D_WORLD* world, WorldLight* light, Zone* zone)   /* 0x10029540 */
{
    int result = 0;
    ReferenceList* list;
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

    if (!(light->flags & 0x40000000)) {
        result = -49858;
        goto done;
    }
    list = &world->zoneReferenceList;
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
