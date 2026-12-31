/* 0x10011a60 t3dUnshareCompositeSpriteDefinition: a composite sprite definition has one user less. It is not freed when that was the
   last. Gives 0. t3dUnshareCompositeSprite has the same code; the linker kept one copy. */
#include "Csprite.h"

int __cdecl t3dUnshareCompositeSpriteDefinition(CompositeSpriteDefinition* definition)   /* 0x10011a60 */
{
    definition->shareCount--;
    return 0;
}
