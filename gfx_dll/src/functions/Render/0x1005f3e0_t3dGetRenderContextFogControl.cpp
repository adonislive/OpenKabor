// 0x1005f3e0 t3dGetRenderContextFogControl: the fog control, 0, 1 or 2 (t3dSetRenderContextFogControl 0x1005f400).
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dGetRenderContextFogControl(T3D_RENDERCONTEXT* context)
{
    return context->fogControl;
}
