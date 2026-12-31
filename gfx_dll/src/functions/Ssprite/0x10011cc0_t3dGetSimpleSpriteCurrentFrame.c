/* 0x10011cc0 t3dGetSimpleSpriteCurrentFrame: the number of the frame that a simple sprite shows, from 0.
   t3dGetCompositeSpriteCurrentFrame has the same code; the linker kept one copy. */
#include "Ssprite.h"

unsigned int __cdecl t3dGetSimpleSpriteCurrentFrame(SimpleSprite* sprite)   /* 0x10011cc0 */
{
    return sprite->currentFrame;
}
