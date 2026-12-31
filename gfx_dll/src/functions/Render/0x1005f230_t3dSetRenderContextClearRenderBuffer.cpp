// 0x1005f230 t3dSetRenderContextClearRenderBuffer: keeps whether the render buffer is to be cleared. Only
// t3dGetRenderContextClearRenderBuffer 0x1005f220 reads it: t3dRenderPartialScene 0x1005fa20 clears without asking. Gives 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextClearRenderBuffer(T3D_RENDERCONTEXT* context, int bClear)
{
    context->bClearRenderBuffer = bClear;
    return 0;
}
