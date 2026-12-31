// 0x1005f3f0 t3dGetRenderContextMaxFogDistance: the greatest fog distance.
// COMPILE_FLAGS: /O2
#include "Render.h"

float t3dGetRenderContextMaxFogDistance(T3D_RENDERCONTEXT* context)
{
    return context->maxFogDistance;
}
