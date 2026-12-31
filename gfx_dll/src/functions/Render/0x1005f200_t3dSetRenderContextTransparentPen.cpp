// 0x1005f200 t3dSetRenderContextTransparentPen: sets the context's transparent pen. The game sets it to 10, but only
// t3dGetRenderContextTransparentPen 0x1005f1f0 reads it. Gives 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextTransparentPen(T3D_RENDERCONTEXT* context, unsigned char pen)
{
    context->transparentPen = pen;
    return 0;
}
