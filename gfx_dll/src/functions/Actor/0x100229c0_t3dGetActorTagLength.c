/* 0x100229c0 t3dGetActorTagLength: gives how long the actor's tag is, 0 without one. t3dGetSimpleSpriteDefinitionTagLength has the same code; the
   linker kept one copy. */
#include "Actor.h"

#include <string.h>

unsigned int __cdecl t3dGetActorTagLength(T3D_ACTORINSTANCE* actor)   /* 0x100229c0 */
{
    if (!actor->tag)
        return 0;
    return strlen(actor->tag);
}
