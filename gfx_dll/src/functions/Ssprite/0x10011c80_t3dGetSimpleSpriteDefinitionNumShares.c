/* 0x10011c80 t3dGetSimpleSpriteDefinitionNumShares: how many use a simple sprite definition; its default instance counts as one.
   t3dGetCompositeSpriteDefinitionNumShares has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dGetSimpleSpriteDefinitionNumShares(SimpleSpriteDefinition* definition)   /* 0x10011c80 */
{
    return definition->shareCount;
}
