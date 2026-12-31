/* 0x1000dc80 t3dGetActorLightRadiusOfInfluence: gives how far the actor's point light shines, or 0 when it has none. */
#include "Actor.h"

float __cdecl t3dGetActorLightRadiusOfInfluence(T3D_ACTORINSTANCE* actor)   /* 0x1000dc80 */
{
    if (!actor->pointLight)
        return 0.0f;
    return actor->pointLight->radiusOfInfluence;
}
