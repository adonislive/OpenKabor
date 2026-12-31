// 0x1005f220 t3dGetRenderContextClearRenderBuffer: what t3dSetRenderContextClearRenderBuffer 0x1005f230 set, 0 at first.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dGetRenderContextClearRenderBuffer(T3D_RENDERCONTEXT* context)
{
    return context->bClearRenderBuffer;
}
