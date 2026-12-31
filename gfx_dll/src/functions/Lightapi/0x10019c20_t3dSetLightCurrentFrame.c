/* 0x10019c20 t3dSetLightCurrentFrame: sets the frame a light shows. Gives 0, -49858 when there is no such frame. */
#include "Lightapi.h"

int __cdecl t3dSetLightCurrentFrame(T3D_LIGHTINSTANCE* light, unsigned int frame)   /* 0x10019c20 */
{
    int result = 0;

    if (frame >= light->definition->numFrames)
        result = -49858;
    else
        light->currentFrame = frame;
    return result;
}
