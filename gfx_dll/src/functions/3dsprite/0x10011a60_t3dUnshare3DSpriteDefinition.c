/* 0x10011a60 t3dUnshare3DSpriteDefinition: a 3D sprite definition has one user less. It is not freed when that was the last. Gives 0.
   t3dUnshareCompositeSprite has the same code; the linker kept one copy. */
#include "3dsprite.h"

int __cdecl t3dUnshare3DSpriteDefinition(Sprite3DDefinition* definition)   /* 0x10011a60 */
{
    definition->shareCount--;
    return 0;
}
