// 0x1005f3a0 t3dGetRenderContextBackgroundRGB: the color that t3dSetRenderContextBackgroundColor 0x1005f3b0 set, black at first.
// COMPILE_FLAGS: /O2
#include "Render.h"

T3D_RGB t3dGetRenderContextBackgroundRGB(T3D_RENDERCONTEXT* context)
{
    return context->backgroundRGB;
}
