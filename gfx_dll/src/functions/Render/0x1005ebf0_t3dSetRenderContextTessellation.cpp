// 0x1005ebf0 t3dSetRenderContextTessellation: keeps whether polygons are to be tessellated; nothing in the DLL reads it. Gives 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextTessellation(T3D_RENDERCONTEXT* context, int bEnable)
{
    context->bTessellation = bEnable;
    return 0;
}
