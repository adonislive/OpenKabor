/* 0x1001aae0 t3dDestroyDirectionalLight: when nothing uses a directional light, takes it out of the regions it shines in, frees it and gives
   0; else gives -49858. The light it shows stays, with one user less. */
#include "Lightapi.h"

int __cdecl t3dDestroyDirectionalLight(T3D_WORLD* world, DirectionalLight* light)   /* 0x1001aae0 */
{
    int result;

    if (light->shareCount > 0)
        return -49858;
    _t3dRemoveFromLitRegions(world, light);
    light->light->shareCount--;
    if (light->flags & 1)
        t3dRemoveEntryFromDictionary(world, light->tag);
    result = _t3dRemoveItemFromList(world, light);
    t3dFreeMemory(light->regionNumbers);
    if (light->tag)
        t3dFreeMemory(light->tag);
    t3dFreeMemory(light);
    return result;
}
