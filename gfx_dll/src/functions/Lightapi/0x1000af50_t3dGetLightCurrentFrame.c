/* 0x1000af50 t3dGetLightCurrentFrame: the frame a light shows, from 0. t3dGet3DSpriteCollisionVolume has the same code; the linker kept
   one copy. */
#include "Lightapi.h"

unsigned int __cdecl t3dGetLightCurrentFrame(T3D_LIGHTINSTANCE* light)   /* 0x1000af50 */
{
    return light->currentFrame;
}
