/* 0x10022d70 t3dSuspendSimpleSpriteAnimation: stops a simple sprite at the frame it shows (suspend not 0) or lets it go on. Going on ors
   `time` into the time when the next frame is due instead of setting it, so that frame can come too late: the DLL's own mistake. Gives
   0. */
#include "Ssprite.h"

int __cdecl t3dSuspendSimpleSpriteAnimation(SimpleSprite* sprite, int suspend, int time)   /* 0x10022d70 */
{
    if (suspend) {
        sprite->flags |= 8;
    } else {
        sprite->flags &= ~8;
        sprite->nextUpdateTime |= time;
    }
    return 0;
}
