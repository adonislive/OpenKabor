// 0x1005f1f0 t3dGetRenderContextTransparentPen: the context's transparent pen: by its name, the number of the palette's color that counts as
// transparent; 0xfd at first.
// COMPILE_FLAGS: /O2
#include "Render.h"

unsigned char t3dGetRenderContextTransparentPen(T3D_RENDERCONTEXT* context)
{
    return context->transparentPen;
}
