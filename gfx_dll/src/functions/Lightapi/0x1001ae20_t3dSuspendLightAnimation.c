/* 0x1001ae20 t3dSuspendLightAnimation: stops a light at the frame it shows (suspend not 0) or lets it go on. Going on ors time
   into the time when the next frame is due instead of setting it, so that frame can come too late: the DLL's own mistake, also made for the
   simple sprites (t3dSuspendSimpleSpriteAnimation 0x10022d70). Gives 0. */
#include "Lightapi.h"

int __cdecl t3dSuspendLightAnimation(T3D_LIGHTINSTANCE* light, int suspend, int time)   /* 0x1001ae20 */
{
    if (suspend) {
        light->flags |= 8;
    } else {
        light->flags &= ~8;
        light->nextUpdateTime |= time;
    }
    return 0;
}
