/* 0x10011e20 t3dIsCompositeSpriteDefinitionInDictionary: 1 when a composite sprite definition is in the world's dictionary, where its
   tag leads to it; else 0. t3dIsCompositeSpriteInDictionary has the same code; the linker kept one copy. */
#include "Csprite.h"

int __cdecl t3dIsCompositeSpriteDefinitionInDictionary(CompositeSpriteDefinition* definition)   /* 0x10011e20 */
{
    return definition->flags & 1;
}
