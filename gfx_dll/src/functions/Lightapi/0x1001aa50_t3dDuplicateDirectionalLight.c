/* 0x1001aa50 t3dDuplicateDirectionalLight: a copy of a directional light, without a tag, that shines in no region at first. */
#include "Lightapi.h"

DirectionalLight* __cdecl t3dDuplicateDirectionalLight(T3D_WORLD* world, DirectionalLight* original)   /* 0x1001aa50 */
{
    DirectionalLight* directional = (DirectionalLight*)t3dAllocateMemory(sizeof(DirectionalLight));

    if (directional) {
        *directional = *original;
        directional->tag = 0;
        directional->flags = 0;
        directional->shareCount = 0;
        directional->maxRegions = 3;
        directional->numRegions = 0;
        directional->regionNumbers = (unsigned int*)t3dAllocateMemory(3 * sizeof(unsigned int));
        if (!directional->regionNumbers) {
            t3dFreeMemory(directional);
            directional = 0;
        } else if (_t3dAddItemToList(world, directional)) {
            t3dFreeMemory(directional->regionNumbers);
            t3dFreeMemory(directional);
            directional = 0;
        } else
            directional->light->shareCount++;
    }
    return directional;
}
