/* 0x1001a4e0 t3dBindPointLightToDAG: from now on a point light goes with one part (dag) of an actor's hierarchical sprite. Gives 0,
   -49858 without one of them. */
#include "Lightapi.h"

int __cdecl t3dBindPointLightToDAG(T3D_WORLD* world, T3D_POINTLIGHT* light, T3D_ACTORINSTANCE* actor, T3D_DAG* dag)   /* 0x1001a4e0 */
{
    if (actor && dag) {
        unbindPointLight(light);
        light->boundDag = dag;
        light->boundActor = actor;
        t3dShareObject(actor);
        t3dShareObject(dag->hierarchicalSprite);
        light->flags |= 0x08000000;
        t3d_unNumBoundPointLights++;
        t3dUpdateBoundPointLight(world, light);
        return 0;
    }
    return -49858;
}
