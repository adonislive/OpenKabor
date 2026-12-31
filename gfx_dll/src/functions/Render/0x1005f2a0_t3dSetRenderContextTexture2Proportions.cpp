// 0x1005f2a0 t3dSetRenderContextTexture2Proportions: sets two proportions, each 0 when not wanted. t3dRenderPartialScene 0x1005fa20 works
// out solidFillDistance and texture2Texture4Area from them, and nothing else in our source uses those. "Texture2" and "Texture4" are from the
// exports' names; what they stand for does not show. Gives 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextTexture2Proportions(T3D_RENDERCONTEXT* context, float solidFill, float texture4)
{
    context->texture2TexturedProportion = 1.0f - solidFill;
    context->texture2Texture4Proportion = texture4;
    if (solidFill <= 0.0f && texture4 <= 0.0f)
        context->bTexture2Proportions = 0;
    else
        context->bTexture2Proportions = 1;
    return 0;
}
