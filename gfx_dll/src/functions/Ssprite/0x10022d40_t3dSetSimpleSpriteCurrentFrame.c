/* 0x10022d40 t3dSetSimpleSpriteCurrentFrame: makes a simple sprite show the frame with this number, from 0. The next one is due when it
   was before. Gives 0, or -49858 when there is no such frame. */
#include "Ssprite.h"

int __cdecl t3dSetSimpleSpriteCurrentFrame(SimpleSprite* sprite, unsigned int frame)   /* 0x10022d40 */
{
    int result = 0;

    if (frame >= sprite->definition->numFrames) {
        result = -49858;
    } else {
        sprite->currentFrame = frame;
        sprite->currentBMInfo = sprite->definition->bmInfoList[frame];
    }
    return result;
}
