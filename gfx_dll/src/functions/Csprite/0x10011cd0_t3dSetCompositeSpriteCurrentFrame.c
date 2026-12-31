/* 0x10011cd0 t3dSetCompositeSpriteCurrentFrame: puts a composite sprite at the frame with this number, from 0. Gives 0, or -49858 when
   there is no such frame. */
#include "Csprite.h"

int __cdecl t3dSetCompositeSpriteCurrentFrame(CompositeSprite* sprite, unsigned int frame)   /* 0x10011cd0 */
{
    int result = 0;

    if (frame >= sprite->definition->numFrames)
        result = -49858;
    else
        sprite->currentFrame = frame;
    return result;
}
