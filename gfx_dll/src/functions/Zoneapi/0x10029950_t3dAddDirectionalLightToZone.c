/* 0x10029950 t3dAddDirectionalLightToZone: lets a directional light shine in all of a zone's regions. It is t3dAddPointLightToZone
   0x10029330 without the test for flag 0x40000000, and in a region's list it puts the light at the front, where point lights go to the
   end. Gives 0, or -49858 when a list can't grow because memory is short; it has changed nothing then. Neither the DLL nor eqgame calls
   it. */
#include <string.h>
#include "Zoneapi.h"

void* __cdecl t3dReallocateMemory(void* old, unsigned int size);                    /* 0x10081280 */

int __cdecl t3dAddDirectionalLightToZone(T3D_WORLD* world, WorldLight* light, Zone* zone)   /* 0x10029950 */
{
    int result = 0;
    T3D_REGION** regions;
    T3D_REGION** regionsEnd;
    T3D_REGION* region;
    T3D_REGIONDYNAMICINFO* contents;
    WorldLight** lights;
    unsigned int* from;
    unsigned int* to;
    unsigned int* end;
    unsigned int* have;
    unsigned int* haveEnd;
    unsigned int* numbers;
    unsigned int* first;
    unsigned int count, size;

    /* the numbers of the zone's regions */
    for (regions = (T3D_REGION**)zone->regions.references, regionsEnd = regions + zone->regions.numReferences,
         to = (unsigned int*)world->regionNumberMemory; regions < regionsEnd; regions++, to++) {
        region = *regions;
        *to = region->number;
    }
    /* without those that the light shines in already */
    have = light->regionNumbers;
    haveEnd = have + light->numRegions;
    from = (unsigned int*)world->regionNumberMemory;
    count = 0;
    end = from + zone->regions.numReferences;
    to = from;
    while (have < haveEnd && from < end) {
        if (*from < *have) {
            *to++ = *from++;
            count++;
        } else if (*from > *have)
            have++;
        else
            from++;
    }
    while (from < end) {
        *to++ = *from++;
        count++;
    }
    if (light->numRegions + count >= light->maxRegions) {
        size = light->numRegions + count;
        numbers = (unsigned int*)t3dReallocateMemory(light->regionNumbers, size * sizeof(unsigned int));
        if (!numbers) {
            result = -49858;
            goto done;
        }
        light->regionNumbers = numbers;
        light->maxRegions = size;
    }
    for (from = (unsigned int*)world->regionNumberMemory, end = from + count; from < end; from++) {
        region = WORLD_REGION(world, *from);
        contents = region->dynamicInfo;
        if (contents->numLights >= contents->maxLights) {
            size = contents->maxLights + (contents->maxLights >> 2) + 1;
            lights = (WorldLight**)t3dReallocateMemory(contents->lights, size * sizeof(WorldLight*));
            if (!lights)
                goto failed;
            contents->lights = lights;
            contents->maxLights = size;
        }
    }
    /* put the two together, from the end */
    numbers = (unsigned int*)world->regionNumberMemory;
    from = numbers + count - 1;
    first = light->regionNumbers;
    have = first + light->numRegions - 1;
    to = have + count;
    while (from >= numbers && have >= first) {
        if (*from > *have)
            *to = *from--;
        else
            *to = *have--;
        to--;
    }
    while (from >= numbers)
        *to-- = *from--;
    light->numRegions += count;
    for (from = (unsigned int*)world->regionNumberMemory, end = from + count; from < end; from++) {
        region = WORLD_REGION(world, *from);
        contents = region->dynamicInfo;
        if (contents->numLights > 0)
            memmove(contents->lights + 1, contents->lights, contents->numLights * sizeof(WorldLight*));
        contents->lights[0] = light;
        contents->numLights++;
    }
done:
    return result;
failed:
    result = -49858;
    goto done;
}
