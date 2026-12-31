/* 0x10011d10 t3dSetSimpleSpriteUpdateInterval: sets how long a simple sprite shows a frame, in milliseconds. The frame it shows now
   still ends when it was due to. Gives 0. t3dSetCompositeSpriteUpdateInterval has the same code; the linker kept one copy. */
#include "Ssprite.h"

int __cdecl t3dSetSimpleSpriteUpdateInterval(SimpleSprite* sprite, int interval)   /* 0x10011d10 */
{
    sprite->updateInterval = interval;
    return 0;
}
