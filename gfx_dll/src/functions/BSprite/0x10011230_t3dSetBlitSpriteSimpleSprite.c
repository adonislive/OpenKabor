/* 0x10011230 t3dSetBlitSpriteSimpleSprite: gives a blit sprite another simple sprite to draw. The old one has one user less, but is not
   freed; the new one has one more. Gives 0. */
#include "BSprite.h"

int __cdecl t3dSetBlitSpriteSimpleSprite(BlitSprite* sprite, T3D_OBJECT* simpleSprite)   /* 0x10011230 */
{
    sprite->simpleSprite->shareCount--;
    sprite->simpleSprite = simpleSprite;
    simpleSprite->shareCount++;
    return 0;
}
