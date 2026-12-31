/* 0x1001a9a0 t3dCreateDirectionalLight: puts a light into the world that comes from far away and shines in one direction (normal); at
   first it shines in no region. Gives the light; the 0 for no memory never comes: t3dAllocateMemory 0x10081140 ends the program instead. */
#include "Lightapi.h"

DirectionalLight* __cdecl t3dCreateDirectionalLight(T3D_WORLD* world, T3D_LIGHTINSTANCE* light, T3D_XYZ* normal)   /* 0x1001a9a0 */
{
    DirectionalLight* directional = (DirectionalLight*)t3dAllocateMemory(sizeof(DirectionalLight));

    if (directional) {
        directional->type = 0x1f;
        directional->tag = 0;
        directional->flags = 0;
        directional->shareCount = 0;
        directional->light = light;
        directional->normal = *normal;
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
            light->shareCount++;
    }
    return directional;
}
