// 0x1005f390 t3dGetRenderContextBackgroundPen: the number that t3dSetRenderContextBackgroundColor 0x1005f3b0 set, 0 at first.
// COMPILE_FLAGS: /O2
#include "Render.h"

unsigned char t3dGetRenderContextBackgroundPen(T3D_RENDERCONTEXT* context)
{
    return context->backgroundPen;
}
