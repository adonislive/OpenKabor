/* 0x10011c80 t3dGetCompositeSpriteNumShares: how many use a composite sprite; 0 for a new one. t3dGetCompositeSpriteDefinitionNumShares
   has the same code; the linker kept one copy. */
#include "Csprite.h"

int __cdecl t3dGetCompositeSpriteNumShares(CompositeSprite* sprite)   /* 0x10011c80 */
{
    return sprite->shareCount;
}
