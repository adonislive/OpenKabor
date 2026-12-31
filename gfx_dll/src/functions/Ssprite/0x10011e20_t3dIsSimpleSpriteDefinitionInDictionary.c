/* 0x10011e20 t3dIsSimpleSpriteDefinitionInDictionary: 1 when a simple sprite definition is in the world's dictionary, where its tag
   leads to it; else 0. t3dIsCompositeSpriteInDictionary has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dIsSimpleSpriteDefinitionInDictionary(SimpleSpriteDefinition* definition)   /* 0x10011e20 */
{
    return definition->flags & 1;
}
