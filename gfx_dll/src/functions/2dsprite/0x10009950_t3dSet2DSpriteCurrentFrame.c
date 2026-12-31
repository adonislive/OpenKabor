/* 0x10009950 t3dSet2DSpriteCurrentFrame: makes a 2D sprite show the frame with this number, from 0. The next one is due when it was
   before. Gives 0, or -49858 when there is no such frame. */
#include "2dsprite.h"

int __cdecl t3dSet2DSpriteCurrentFrame(Sprite2D* sprite, unsigned int frame)   /* 0x10009950 */
{
    int result = 0;

    if (frame >= sprite->definition->numFrames)
        result = -49858;
    else
        sprite->currentFrame = frame;
    return result;
}
