// 0x1005f4a0 t3dGetRenderContextNoFogDistance: the distance without fog, which counts with fog control 2.
// COMPILE_FLAGS: /O2
#include "Render.h"

float t3dGetRenderContextNoFogDistance(T3D_RENDERCONTEXT* context)
{
    return context->noFogDistance;
}
