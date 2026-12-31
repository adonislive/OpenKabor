// 0x1005f290 t3dGetRenderContextTexture2Texture4Proportion: the Texture4 proportion that t3dSetRenderContextTexture2Proportions 0x1005f2a0 set.
// COMPILE_FLAGS: /O2
#include "Render.h"

float t3dGetRenderContextTexture2Texture4Proportion(T3D_RENDERCONTEXT* context)
{
    return context->texture2Texture4Proportion;
}
