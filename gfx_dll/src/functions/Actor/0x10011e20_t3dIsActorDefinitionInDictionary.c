/* 0x10011e20 t3dIsActorDefinitionInDictionary: gives 1 when the definition's tag is in the dictionary, else 0. t3dIsCompositeSpriteInDictionary
   has the same code; the linker kept one copy. */
#include "Actor.h"

int __cdecl t3dIsActorDefinitionInDictionary(T3D_ACTORDEFINITION* definition)   /* 0x10011e20 */
{
    return definition->flags & 1;
}
