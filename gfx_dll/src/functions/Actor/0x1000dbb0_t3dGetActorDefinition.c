/* 0x1000dbb0 t3dGetActorDefinition: gives the definition the actor was made from. */
#include "Actor.h"

T3D_ACTORDEFINITION* __cdecl t3dGetActorDefinition(T3D_ACTORINSTANCE* actor)   /* 0x1000dbb0 */
{
    return actor->definition;
}
