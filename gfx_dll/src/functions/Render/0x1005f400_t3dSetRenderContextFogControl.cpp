// 0x1005f400 t3dSetRenderContextFogControl: sets the fog control, 0, 1 or 2, and with 1 and 2 the greatest fog distance. Gives 0,
// -1 for another control, -2 for a distance that is not above 0. The DLL's own mistake: then the new control is set already, and the
// distances are still the old ones. With 2 t3dRenderPartialScene 0x1005fa20 makes noFogDistance the context's fogStartDistance, else 0.
// Apart from the functions that hand them out, nothing in our source reads the context's fog numbers: the fog that is drawn is the
// device's, set by t3dSetFog 0x1006bed0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextFogControl(T3D_RENDERCONTEXT* context, int control, float maxDistance)
{
    switch (control) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        break;
    default:
        return -1;
    }
    context->fogControl = control;
    if (control) {
        if (maxDistance <= 0.0f)
            return -2;
        context->maxFogDistance = maxDistance;
        context->inverseMaxFogDistance = 1.0f / maxDistance;
        context->sixteenthMaxFogDistance = maxDistance * 0.0625f;
    }
    return 0;
}
