/* 0x10019bc0 t3dDestroyLight: frees a light when nothing uses it, and gives 0; else gives -49858. */
#include "Lightapi.h"

int __cdecl t3dDestroyLight(T3D_WORLD* world, T3D_LIGHTINSTANCE* light)   /* 0x10019bc0 */
{
    int result;

    if (light->shareCount)
        return -49858;
    light->definition->shareCount--;
    if (light->flags & 1)
        t3dRemoveEntryFromDictionary(world, light->tag);
    result = _t3dRemoveItemFromList(world, light);
    if (light->tag)
        t3dFreeMemory(light->tag);
    t3dFreeMemory(light);
    return result;
}
