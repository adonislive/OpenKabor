// 0x1005f250 t3dGetRenderContextMipMapsEnabled: the context's bMipMapsEnabled. Nothing in the DLL sets it, so it is always 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dGetRenderContextMipMapsEnabled(T3D_RENDERCONTEXT* context)
{
    return context->bMipMapsEnabled;
}
