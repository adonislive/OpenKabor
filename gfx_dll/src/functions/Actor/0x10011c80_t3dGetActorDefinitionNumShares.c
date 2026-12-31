/* 0x10011c80 t3dGetActorDefinitionNumShares: gives how many use the definition, the definition itself counted as one.
   t3dGetCompositeSpriteDefinitionNumShares has the same code; the linker kept one copy. */
#include "Actor.h"

int __cdecl t3dGetActorDefinitionNumShares(T3D_ACTORDEFINITION* definition)   /* 0x10011c80 */
{
    return definition->shareCount;
}
