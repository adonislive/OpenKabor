/* 0x1001ac10 t3dAddDirectionalLightToRegion: lets a directional light shine in one region more; it goes to the front of the region's
   list, where the point lights go to the end. Gives 0, -49858 for a region whose dynamicInfo has no lights, and when a list can't grow
   because memory is short. */
#include "Lightapi.h"

int __cdecl t3dAddDirectionalLightToRegion(T3D_WORLD* world, DirectionalLight* light, unsigned int number)   /* 0x1001ac10 */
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
    if (contents->numLights > 0)
        memmove(contents->lights + 1, contents->lights, contents->numLights * sizeof(WorldLight*));
    contents->lights[0] = (WorldLight*)light;
    contents->numLights++;
    place = &light->regionNumbers[low];
    if ((unsigned int)low < light->numRegions)
        memmove(place + 1, place, (light->numRegions - low) * sizeof(unsigned int));
    *place = number;
    light->numRegions++;
done:
    return result;
}
