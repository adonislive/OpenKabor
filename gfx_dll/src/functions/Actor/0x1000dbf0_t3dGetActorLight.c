/* 0x1000dbf0 t3dGetActorLight: gives the light of the actor's point light, or 0 when it has none. */
#include "Actor.h"

T3D_LIGHTINSTANCE* __cdecl t3dGetActorLight(T3D_ACTORINSTANCE* actor)   /* 0x1000dbf0 */
{
    if (!actor->pointLight)
        return 0;
    return actor->pointLight->light;
}
