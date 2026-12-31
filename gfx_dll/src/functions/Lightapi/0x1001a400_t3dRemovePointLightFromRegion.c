/* 0x1001a400 t3dRemovePointLightFromRegion: lets a point light no longer shine in a region; only for one whose regions are fixed (flag
   0x40000000). Gives 0, -49858 for another light. It looks for the region as if the light's region numbers were in rising order:
   t3dAddPointLightToZone 0x10029330 tells of that mistake. Closing the gap it also moves one number too many, read from behind the last one;
   that does no harm. */
#include "Lightapi.h"

int __cdecl t3dRemovePointLightFromRegion(T3D_WORLD* world, T3D_POINTLIGHT* light, unsigned int number)   /* 0x1001a400 */
{
    int low;
    int high;
    int middle;
    unsigned int* place;
    WorldLight** lights;
    WorldLight** end;
    T3D_REGIONDYNAMICINFO* contents;

    if (!(light->flags & 0x40000000))
        return -49858;
    low = 0;
    high = light->numRegions - 1;
    while (high >= low) {
        middle = (high + low) >> 1;
        if (light->regionNumbers[middle] == number)
            break;
        if (light->regionNumbers[middle] > number)
            high = middle - 1;
        else
            low = middle + 1;
    }
    if (high >= low) {
        place = &light->regionNumbers[middle];
        memmove(place, place + 1, (light->numRegions - middle) * sizeof(unsigned int));
        light->numRegions--;
        contents = WORLD_REGION(world, number)->dynamicInfo;
        switch (contents->type) {
        case 0x27:
        case 0x29:
            for (lights = contents->lights, end = lights + contents->numLights; lights < end; lights++) {
                if (*lights == (WorldLight*)light) {
                    end--;
                    if (lights != end)
                        memmove(lights, lights + 1, (end - lights) * sizeof(*lights));
                    contents->numLights--;
                    break;
                }
            }
            break;
        }
    }
    return 0;
}
