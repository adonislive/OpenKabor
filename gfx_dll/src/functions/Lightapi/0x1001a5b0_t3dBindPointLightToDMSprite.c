/* 0x1001a5b0 t3dBindPointLightToDMSprite: from now on a point light goes with an actor's DM sprite, at that sprite's lightOffset. Gives
   0, -49858 without one of them. */
#include "Lightapi.h"
#include "Dmsprite.h"

int __cdecl t3dBindPointLightToDMSprite(T3D_WORLD* world, T3D_POINTLIGHT* light, T3D_ACTORINSTANCE* actor, S3D_DMSPRITEINSTANCE* sprite)   /* 0x1001a5b0 */
{
    if (actor && sprite) {
        unbindPointLight(light);
        light->boundActor = actor;
        light->boundDMSprite = sprite;
        t3dShareObject(actor);
        t3dShareObject(sprite);
        light->flags |= 0x08000000;
        t3d_unNumBoundPointLights++;
        t3dUpdateBoundPointLight(world, light);
        return 0;
    }
    return -49858;
}
