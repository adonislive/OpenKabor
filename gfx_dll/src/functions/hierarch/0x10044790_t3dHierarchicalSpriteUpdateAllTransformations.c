/* 0x10044790 t3dHierarchicalSpriteUpdateAllTransformations: works out where an actor and all parts of its hierarchical sprite are now.
   Gives 0; its -49858 never comes, because _t3dComputeObjectToWorldCoefficients 0x10047820 always gives 1. */
// COMPILE_FLAGS: /O2
#include "Zoneapi.h"
#include "Hsprite.h"

int __cdecl _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);    /* 0x10047820 */
void __cdecl _t3dHierarchicalSpriteUpdate(T3D_HIERARCHICALSPRITEINSTANCE* sprite, unsigned int now);                 /* 0x10016690 */
T3D_DAG* __cdecl _t3dHierarchicalSpriteBuildTransforms(T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* sprite, unsigned long* unused,
    unsigned long* count, T3D_DAG* next, unsigned long now);                                               /* 0x10043b90 */

int __cdecl t3dHierarchicalSpriteUpdateAllTransformations(T3D_HIERARCHICALSPRITEINSTANCE* sprite, T3D_WORLD* world, T3D_ACTORINSTANCE* actor)
{
    unsigned long unused, count;

    if (_t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location) < 0)
        return -49858;
    unused = 0;
    count = 0;
    _t3dHierarchicalSpriteUpdate(sprite, world->time);
    _t3dHierarchicalSpriteBuildTransforms(actor, sprite, &unused, &count, NULL, world->time);
    sprite->updateTime = world->time;
    return 0;
}
