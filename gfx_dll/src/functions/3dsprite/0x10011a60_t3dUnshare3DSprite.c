/* 0x10011a60 t3dUnshare3DSprite: a 3D sprite has one user less. It is not freed when that was the last. Gives 0. t3dUnshareCompositeSprite has
   the same code; the linker kept one copy. */
#include "3dsprite.h"

int __cdecl t3dUnshare3DSprite(Sprite3D* sprite)   /* 0x10011a60 */
{
    sprite->shareCount--;
    return 0;
}
