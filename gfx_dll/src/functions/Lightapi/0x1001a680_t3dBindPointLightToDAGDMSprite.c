/* 0x1001a680 t3dBindPointLightToDAGDMSprite: from now on a point light goes with a DM sprite at one part (dag) of an actor's hierarchical
   sprite, at the DM sprite's lightOffset. Gives 0, -49858 without an actor or a DM sprite. The DLL's own mistake: dag is not
   tested, and without one it crashes. */
#include "Lightapi.h"
#include "Dmsprite.h"

int __cdecl t3dBindPointLightToDAGDMSprite(T3D_WORLD* world, T3D_POINTLIGHT* light, T3D_ACTORINSTANCE* actor, T3D_DAG* dag,
    S3D_DMSPRITEINSTANCE* sprite)   /* 0x1001a680 */
{
    if (actor && sprite) {
        unbindPointLight(light);
        light->boundDag = dag;
        light->boundDMSprite = sprite;
        light->boundActor = actor;
        t3dShareObject(actor);
        t3dShareObject(sprite);
        t3dShareObject(dag->hierarchicalSprite);
        light->flags |= 0x08000000;
        t3d_unNumBoundPointLights++;
        t3dUpdateBoundPointLight(world, light);
        return 0;
    }
    return -49858;
}
