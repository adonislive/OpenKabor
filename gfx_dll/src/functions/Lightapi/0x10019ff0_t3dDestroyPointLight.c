/* 0x10019ff0 t3dDestroyPointLight: takes a point light out of the regions it shines in, away from its actor and from what it is bound to,
   and out of the dictionary if it is there, and frees it with its tag; the light it shows stays, with one user less. Gives 0, what
   _t3dRemoveItemFromList 0x1001bc40 gives for a point light. */
#include "Lightapi.h"

int __cdecl t3dDestroyPointLight(T3D_WORLD* world, T3D_POINTLIGHT* light)   /* 0x10019ff0 */
{
    int result;

    if (light->actorNumber >= 0)
        ((T3D_ACTORINSTANCE**)world->actorInstanceList)[light->actorNumber]->pointLight = 0;
    _t3dRemoveFromLitRegions(world, light);
    light->light->shareCount--;
    unbindPointLight(light);
    if (light->flags & 1)
        t3dRemoveEntryFromDictionary(world, light->tag);
    result = _t3dRemoveItemFromList(world, light);
    t3dFreeMemory(light->regionNumbers);
    if (light->tag)
        t3dFreeMemory(light->tag);
    t3dFreeMemory(light);
    return result;
}
