/* 0x10011cc0 t3dGetLightUpdateInterval: how long a frame of a light lasts, in milliseconds. t3dGetCompositeSpriteCurrentFrame has the
   same code; the linker kept one copy. */
#include "Lightapi.h"

int __cdecl t3dGetLightUpdateInterval(T3D_LIGHTINSTANCE* light)   /* 0x10011cc0 */
{
    return light->updateInterval;
}
