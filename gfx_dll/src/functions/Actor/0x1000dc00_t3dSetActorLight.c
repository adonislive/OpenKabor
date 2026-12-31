/* 0x1000dc00 t3dSetActorLight: gives the actor's point light another light; an actor without a point light gets one, at its place and with
   radius 0. 0 for the light destroys the point light. Gives 0, or -49858 when a new point light is not made because there is no memory
   for it in the list of a region it reaches (t3dCreatePointLightEx 0x10019e00). */
#include "Actor.h"

int __cdecl t3dSetActorLight(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_LIGHTINSTANCE* light)   /* 0x1000dc00 */
{
    int result = 0;

    if (actor->pointLight) {
        if (!light) {
            t3dDestroyPointLight(world, actor->pointLight);
            actor->pointLight = 0;
        } else {
            actor->pointLight->light->shareCount--;
            actor->pointLight->light = light;
            light->shareCount++;
        }
    } else if (light) {
        actor->pointLight = t3dCreatePointLightEx(world, light, &actor->location.position, 0.0f, 1);
        if (!actor->pointLight)
            result = -49858;
        else
            actor->pointLight->actorNumber = actor->number;
    }
    return result;
}
