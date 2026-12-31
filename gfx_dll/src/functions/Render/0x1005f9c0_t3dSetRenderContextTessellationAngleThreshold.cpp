// 0x1005f9c0 t3dSetRenderContextTessellationAngleThreshold: keeps the tessellation angle threshold (512 to the circle) as its cosine,
// above 256, half a turn, as -1; nothing in the DLL reads it. Gives 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextTessellationAngleThreshold(T3D_RENDERCONTEXT* context, float angle)
{
    if (angle >= 256.00003f) {          /* the DLL's number is a little above 256 */
        context->tessellationAngleThreshold = -1.0f;
        return 0;
    }
    context->tessellationAngleThreshold = t3dFloatCosine(angle);
    return 0;
}
