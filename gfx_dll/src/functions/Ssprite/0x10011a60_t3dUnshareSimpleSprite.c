/* 0x10011a60 t3dUnshareSimpleSprite: a simple sprite has one user less. It is not freed when that was the last. Gives 0.
   t3dUnshareCompositeSprite has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dUnshareSimpleSprite(SimpleSprite* sprite)   /* 0x10011a60 */
{
    sprite->shareCount--;
    return 0;
}
