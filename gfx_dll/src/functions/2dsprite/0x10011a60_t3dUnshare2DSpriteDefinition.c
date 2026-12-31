/* 0x10011a60 t3dUnshare2DSpriteDefinition: a 2D sprite definition has one user less. It is not freed when that was the last. Gives 0.
   t3dUnshareCompositeSprite has the same code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dUnshare2DSpriteDefinition(Sprite2DDefinition* definition)   /* 0x10011a60 */
{
    definition->shareCount--;
    return 0;
}
