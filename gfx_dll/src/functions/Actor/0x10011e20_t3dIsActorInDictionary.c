/* 0x10011e20 t3dIsActorInDictionary: gives 1 when the actor's tag is in the dictionary, else 0. t3dIsCompositeSpriteInDictionary has the same
   code; the linker kept one copy. */
#include "Actor.h"

int __cdecl t3dIsActorInDictionary(T3D_ACTORINSTANCE* actor)   /* 0x10011e20 */
{
    return actor->flags & 1;
}
