// 0x1005f260 t3dGetRenderContextMipMapSharpness: the context's mipMapSharpness. Nothing in the DLL sets it, so it is always 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

float t3dGetRenderContextMipMapSharpness(T3D_RENDERCONTEXT* context)
{
    return context->mipMapSharpness;
}
