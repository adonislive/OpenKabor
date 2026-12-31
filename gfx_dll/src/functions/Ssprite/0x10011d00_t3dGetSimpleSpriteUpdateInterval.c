/* 0x10011d00 t3dGetSimpleSpriteUpdateInterval: how long a simple sprite shows a frame, in milliseconds.
   t3dGetCompositeSpriteUpdateInterval has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dGetSimpleSpriteUpdateInterval(SimpleSprite* sprite)   /* 0x10011d00 */
{
    return sprite->updateInterval;
}
