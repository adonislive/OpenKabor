/* 0x10009ae0 t3dSuspend2DSpriteAnimation: stops a 2D sprite at the frame it shows (suspend not 0) or lets it go on. Going on ors `time`
   into the time when the next frame is due instead of setting it, so that frame can come too late: the DLL's own mistake. Gives 0. */
#include "2dsprite.h"

int __cdecl t3dSuspend2DSpriteAnimation(Sprite2D* sprite, int suspend, unsigned int time)   /* 0x10009ae0 */
{
    if (suspend) {
        sprite->flags |= 8;
        return 0;
    }
    sprite->flags &= ~8;
    sprite->nextUpdateTime |= time;
    return 0;
}
