/* 0x1000dca0 t3dSetActorLightRadiusOfInfluence: sets how far the actor's point light shines. Gives 0, or -49858 when it has none, when
   that light never moves (flag 0x80000000), or when a region's list of lights can't grow because memory is short
   (t3dSetPointLightRadiusOfInfluence 0x1001a1a0). */
#include "Actor.h"

int __cdecl t3dSetActorLightRadiusOfInfluence(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, float radius)   /* 0x1000dca0 */
{
    if (!actor->pointLight)
        return -49858;
    return t3dSetPointLightRadiusOfInfluence(world, actor->pointLight, radius);
}
