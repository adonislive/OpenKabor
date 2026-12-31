/* 0x10011c80 t3dGet2DSpriteNumShares: how many use a 2D sprite; 0 for a new one. t3dGetCompositeSpriteDefinitionNumShares has the same
   code; the linker kept one copy. */
#include "2dsprite.h"

int __cdecl t3dGet2DSpriteNumShares(Sprite2D* sprite)   /* 0x10011c80 */
{
    return sprite->shareCount;
}
