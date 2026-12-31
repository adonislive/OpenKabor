// 0x1005eb50 t3dGetRenderContextUserDefinedRenderMethod: the render method at a place in
// the context's list of the game's own render methods; 7 when the list has no such place, which is also what each place holds at first.
// COMPILE_FLAGS: /O2
#include "Render.h"

extern "C" unsigned int t3dGetRenderContextUserDefinedRenderMethod(T3D_RENDERCONTEXT* context, unsigned int index)
{
    index &= 0x7fffffff;
    if (index >= context->numUserDefinedRenderMethods)
        return 7;
    return context->userDefinedRenderMethods[index];
}
