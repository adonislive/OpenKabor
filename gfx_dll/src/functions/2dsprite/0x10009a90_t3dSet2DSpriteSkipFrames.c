/* 0x10009a90 t3dSet2DSpriteSkipFrames: sets whether a 2D sprite leaves out frames when it is late (not 0) or shows each one (0). Gives
   0. */
#include "2dsprite.h"

int __cdecl t3dSet2DSpriteSkipFrames(Sprite2D* sprite, unsigned int skip)   /* 0x10009a90 */
{
    sprite->skipFrames = skip;
    return 0;
}
