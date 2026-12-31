/* 0x1001a2c0 t3dAddPointLightToRegion: lets a point light shine in one region more; only for one whose regions are fixed (flag
   0x40000000). Gives 0, -49858 for another light, for a region whose dynamicInfo has no lights, and when a list can't grow because memory
   is short. It looks for the region as if the light's region numbers were in rising order: t3dAddPointLightToZone 0x10029330 tells of
   that mistake. */
#include "Lightapi.h"

int __cdecl t3dAddPointLightToRegion(T3D_WORLD* world, T3D_POINTLIGHT* light, unsigned int number)   /* 0x1001a2c0 */
{
    int result = 0;
    int low;
    int high;
    int middle;
    unsigned int room;
    unsigned int* numbers;
    unsigned int* place;
    WorldLight** lights;
    T3D_REGIONDYNAMICINFO* contents;

    if (!(light->flags & 0x40000000)) {
        result = -49858;
        goto done;
    }
    low = 0;
    high = light->numRegions - 1;
    while (high >= low) {
        middle = (high + low) >> 1;
        if (light->regionNumbers[middle] == number)
            goto done;
        if (light->regionNumbers[middle] > number)
            high = middle - 1;
        else
            low = middle + 1;
    }
    if (light->numRegions >= light->maxRegions) {
        room = light->maxRegions / 4 + light->maxRegions + 1;
        numbers = (unsigned int*)t3dReallocateMemory(light->regionNumbers, room * sizeof(unsigned int));
        if (!numbers) {
            result = -49858;
            goto done;
        }
        light->regionNumbers = numbers;
        light->maxRegions = room;
    }
    contents = WORLD_REGION(world, number)->dynamicInfo;
    switch (contents->type) {
    case 0x27:
    case 0x29:
        break;
    default:
        result = -49858;
        goto done;
    }
    if (contents->numLights >= contents->maxLights) {
        room = contents->maxLights / 4 + contents->maxLights + 1;
        lights = (WorldLight**)t3dReallocateMemory(contents->lights, room * sizeof(WorldLight*));
        if (!lights) {
            result = -49858;
            goto done;
        }
        contents->lights = lights;
        contents->maxLights = room;
    }
    contents->lights[contents->numLights] = (WorldLight*)light;
    contents->numLights++;
    place = &light->regionNumbers[low];
    if ((unsigned int)low < light->numRegions)
        memmove(place + 1, place, (light->numRegions - low) * sizeof(unsigned int));
    *place = number;
    light->numRegions++;
done:
    return result;
}
