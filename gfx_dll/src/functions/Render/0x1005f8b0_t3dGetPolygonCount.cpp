// 0x1005f8b0 t3dGetPolygonCount: how many polygons of the last picture the DLL turned into the picture itself. Those the card turns, all the
// DM sprites' with g_bUseTnL 0x100f9238, are not counted.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dGetPolygonCount(T3D_RENDERCONTEXT* context)
{
    return context->polygonCount;
}
