/* 0x10019ae0 t3dCreateLight: a light that shows a definition, copied from its default instance, without a tag. Its next frame is due one
   update interval from now. */
#include "Lightapi.h"

T3D_LIGHTINSTANCE* __cdecl t3dCreateLight(T3D_WORLD* world, T3D_LIGHTDEFINITION* definition)   /* 0x10019ae0 */
{
    T3D_LIGHTINSTANCE* light = (T3D_LIGHTINSTANCE*)t3dAllocateMemory(sizeof(T3D_LIGHTINSTANCE));

    if (light) {
        *light = *definition->defaultInstance;
        light->tag = 0;
        light->flags = 0;
        light->shareCount = 0;
        light->nextUpdateTime = light->updateInterval + world->time;
        if (_t3dAddItemToList(world, light)) {
            t3dFreeMemory(light);
            light = 0;
        } else
            definition->shareCount++;
    }
    return light;
}
