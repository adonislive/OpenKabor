/* 0x10011c80 t3dGet3DSpriteNumShares: how many use a 3D sprite; 0 for a new one. t3dGetCompositeSpriteDefinitionNumShares has the same code;
   the linker kept one copy. */
#include "3dsprite.h"

int __cdecl t3dGet3DSpriteNumShares(Sprite3D* sprite)   /* 0x10011c80 */
{
    return sprite->shareCount;
}
