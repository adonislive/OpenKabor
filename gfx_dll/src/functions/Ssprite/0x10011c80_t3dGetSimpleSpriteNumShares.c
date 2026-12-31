/* 0x10011c80 t3dGetSimpleSpriteNumShares: how many use a simple sprite; 0 for a new one. t3dGetCompositeSpriteDefinitionNumShares has
   the same code; the linker kept one copy. */
#include "Ssprite.h"

unsigned int __cdecl t3dGetSimpleSpriteNumShares(SimpleSprite* sprite)   /* 0x10011c80 */
{
    return sprite->shareCount;
}
