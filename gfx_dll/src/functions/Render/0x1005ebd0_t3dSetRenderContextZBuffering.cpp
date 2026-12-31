// 0x1005ebd0 t3dSetRenderContextZBuffering: keeps whether the z-buffer is to be used. The game asks for it, but nothing in the DLL reads it:
// t3dD3DSetDefaultRenderState 0x1006f010 turns the z-buffer on in any case. Gives 0.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextZBuffering(T3D_RENDERCONTEXT* context, int bEnable)
{
    context->bZBuffering = bEnable;
    return 0;
}
