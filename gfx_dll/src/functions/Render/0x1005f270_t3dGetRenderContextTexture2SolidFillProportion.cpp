// 0x1005f270 t3dGetRenderContextTexture2SolidFillProportion: the solid fill proportion that t3dSetRenderContextTexture2Proportions 0x1005f2a0 set.
// COMPILE_FLAGS: /O2
#include "Render.h"

float t3dGetRenderContextTexture2SolidFillProportion(T3D_RENDERCONTEXT* context)
{
    return 1.0f - context->texture2TexturedProportion;
}
