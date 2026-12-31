// 0x1005f3b0 t3dSetRenderContextBackgroundColor: keeps a background color: its number in the palette, and the color itself if it is given. Only
// t3dGetRenderContextBackgroundPen 0x1005f390 and t3dGetRenderContextBackgroundRGB 0x1005f3a0 read them. Gives 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextBackgroundColor(T3D_RENDERCONTEXT* context, unsigned char pen, T3D_RGB* rgb)
{
    context->backgroundPen = pen;
    if (rgb)
        context->backgroundRGB = *rgb;
    return 0;
}
