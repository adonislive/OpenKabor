/* 0x10019b50 t3dDuplicateLight: a copy of a light, without a tag. Its next frame is due one update interval from now. */
#include "Lightapi.h"

T3D_LIGHTINSTANCE* __cdecl t3dDuplicateLight(T3D_WORLD* world, T3D_LIGHTINSTANCE* original)   /* 0x10019b50 */
{
    T3D_LIGHTINSTANCE* light = (T3D_LIGHTINSTANCE*)t3dAllocateMemory(sizeof(T3D_LIGHTINSTANCE));

    if (light) {
        *light = *original;
        light->tag = 0;
        light->flags = 0;
        light->shareCount = 0;
        light->nextUpdateTime = light->updateInterval + world->time;
        if (_t3dAddItemToList(world, light)) {
            t3dFreeMemory(light);
            light = 0;
        } else
            light->definition->shareCount++;
    }
    return light;
}
