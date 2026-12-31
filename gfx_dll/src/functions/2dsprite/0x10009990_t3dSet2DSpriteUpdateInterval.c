/* 0x10009990 t3dSet2DSpriteUpdateInterval: sets how long a 2D sprite shows a frame, in milliseconds. The frame it shows now still ends
   when it was due to. Gives 0. */
#include "2dsprite.h"

int __cdecl t3dSet2DSpriteUpdateInterval(Sprite2D* sprite, unsigned int interval)   /* 0x10009990 */
{
    sprite->updateInterval = interval;
    return 0;
}
