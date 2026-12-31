// 0x1005f9a0 t3dSetRenderContextTessellationIntensityThreshold: keeps the tessellation intensity threshold, 0.1 at first; nothing in the
// DLL reads it. Gives 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextTessellationIntensityThreshold(T3D_RENDERCONTEXT* context, float threshold)
{
    context->tessellationIntensityThreshold = threshold;
    return 0;
}
