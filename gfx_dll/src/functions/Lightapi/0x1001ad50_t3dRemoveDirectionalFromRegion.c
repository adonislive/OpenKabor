/* 0x1001ad50 t3dRemoveDirectionalFromRegion: lets a directional light no longer shine in a region. Gives 0. The DLL's own mistake: closing the
   gap in the light's list it moves one number too many, read from behind the last one; that does no harm. */
#include "Lightapi.h"

int __cdecl t3dRemoveDirectionalFromRegion(T3D_WORLD* world, DirectionalLight* light, unsigned int number)   /* 0x1001ad50 */
{
    int low = 0;
    int high;
    int middle;
    unsigned int* place;
    WorldLight** lights;
    WorldLight** end;
    T3D_REGIONDYNAMICINFO* contents;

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
