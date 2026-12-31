/* 0x10011e20 t3dIs2DSpriteInDictionary: 1 when a 2D sprite is in the world's dictionary, where its tag leads to it; else 0.
   t3dIsCompositeSpriteInDictionary has the same code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dIs2DSpriteInDictionary(Sprite2D* sprite)   /* 0x10011e20 */
{
    return sprite->flags & 1;
}
