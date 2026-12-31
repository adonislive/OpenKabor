/* 0x10019df0 t3dSetLightSkipFrames: sets whether a light skips frames when it is late. Gives 0. t3dSetTrackDefaultUpdateInterval and
   t3dSetZoneUserData have the same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dSetLightSkipFrames(T3D_LIGHTINSTANCE* light, int skip)   /* 0x10019df0 */
{
    light->skipFrames = skip;
    return 0;
}
