/* 0x10011a60 t3dUnshare2DSprite: a 2D sprite has one user less. It is not freed when that was the last. Gives 0.
   t3dUnshareCompositeSprite has the same code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dUnshare2DSprite(Sprite2D* sprite)   /* 0x10011a60 */
{
    sprite->shareCount--;
    return 0;
}
