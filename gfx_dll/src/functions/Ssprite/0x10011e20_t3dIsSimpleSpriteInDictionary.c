/* 0x10011e20 t3dIsSimpleSpriteInDictionary: 1 when a simple sprite is in the world's dictionary, where its tag leads to it; else 0.
   t3dIsCompositeSpriteInDictionary has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dIsSimpleSpriteInDictionary(SimpleSprite* sprite)   /* 0x10011e20 */
{
    return sprite->flags & 1;
}
