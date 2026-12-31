/* 0x10011250 t3dGet2DSpriteCurrentFrame: the number of the frame that a 2D sprite shows, from 0. t3dGetBlitSpriteSimpleSprite has the
   same code; the linker kept one copy. */
#include "2dsprite.h"

unsigned int __cdecl t3dGet2DSpriteCurrentFrame(Sprite2D* sprite)   /* 0x10011250 */
{
    return sprite->currentFrame;
}
