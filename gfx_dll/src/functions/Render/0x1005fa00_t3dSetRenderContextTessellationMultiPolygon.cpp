// 0x1005fa00 t3dSetRenderContextTessellationMultiPolygon: keeps bTessellationMultiPolygon: by its name, whether several polygons are to be
// tessellated together. Nothing in the DLL reads it. Gives 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextTessellationMultiPolygon(T3D_RENDERCONTEXT* context, int bEnable)
{
    context->bTessellationMultiPolygon = bEnable;
    return 0;
}
