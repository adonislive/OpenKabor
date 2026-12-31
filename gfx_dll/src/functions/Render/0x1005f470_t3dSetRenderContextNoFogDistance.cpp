// 0x1005f470 t3dSetRenderContextNoFogDistance: sets the distance without fog, which counts with fog control 2 (t3dSetRenderContextFogControl
// 0x1005f400). Gives 0, -49858 for a distance below 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextNoFogDistance(T3D_RENDERCONTEXT* context, float distance)
{
    if (distance >= 0.0f) {
        context->noFogDistance = distance;
        return 0;
    }
    return -49858;
}
