/* 0x1000dbe0 t3dIsActorAIActive: gives 1 when the actor's AI is among the active ones (t3dActivateAI 0x1000cf40), else 0. */
#include "Actor.h"

int __cdecl t3dIsActorAIActive(T3D_ACTORINSTANCE* actor)   /* 0x1000dbe0 */
{
    return actor->activeAI != 0;
}
