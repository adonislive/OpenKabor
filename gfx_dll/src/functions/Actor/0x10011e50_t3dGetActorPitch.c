/* 0x10011e50 t3dGetActorPitch: gives how far the actor looks up or down; 512 to the circle. t3dGetCompositeSpriteDefinitionBoundingRadius has the
   same code; the linker kept one copy. */
#include "Actor.h"

float __cdecl t3dGetActorPitch(T3D_ACTORINSTANCE* actor)   /* 0x10011e50 */
{
    return actor->location.pitch;
}
