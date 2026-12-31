/* 0x10009a80 t3dGet2DSpriteSkipFrames: whether a 2D sprite leaves out frames when it is late (not 0) or shows each one (0). */
#include "2dsprite.h"

unsigned int __cdecl t3dGet2DSpriteSkipFrames(Sprite2D* sprite)   /* 0x10009a80 */
{
    return sprite->skipFrames;
}
