/* 0x10014aa0 t3dGetLightSkipFrames: whether a light skips frames when it is late. s3dGetDMRGBTrackNumCycles has the same code; the
   linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dGetLightSkipFrames(T3D_LIGHTINSTANCE* light)   /* 0x10014aa0 */
{
    return light->skipFrames;
}
