// 0x1005f8c0 t3dGetRegionCount: how many regions of the last picture were drawn.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dGetRegionCount(T3D_RENDERCONTEXT* context)
{
    return context->regionCount;
}
