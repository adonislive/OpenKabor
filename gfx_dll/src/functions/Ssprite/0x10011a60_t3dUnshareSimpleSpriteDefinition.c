/* 0x10011a60 t3dUnshareSimpleSpriteDefinition: a simple sprite definition has one user less. It is not freed when that was the last.
   Gives 0. t3dUnshareCompositeSprite has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dUnshareSimpleSpriteDefinition(SimpleSpriteDefinition* definition)   /* 0x10011a60 */
{
    definition->shareCount--;
    return 0;
}
