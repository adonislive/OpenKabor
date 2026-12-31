/* 0x10009980 t3dGet2DSpriteUpdateInterval: how long a 2D sprite shows a frame, in milliseconds. */
#include "2dsprite.h"

unsigned int __cdecl t3dGet2DSpriteUpdateInterval(Sprite2D* sprite)   /* 0x10009980 */
{
    return sprite->updateInterval;
}
