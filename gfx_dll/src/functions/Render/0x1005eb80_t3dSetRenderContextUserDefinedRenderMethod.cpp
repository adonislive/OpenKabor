// 0x1005eb80 t3dSetRenderContextUserDefinedRenderMethod: puts a render method into
// the context's list of the game's own render methods. Gives 1, -8212 when the list has no such place or the method has
// 0x80000000 (it would itself stand for a place in the list).
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextUserDefinedRenderMethod(T3D_RENDERCONTEXT* context, unsigned int index, unsigned int method)
{
    int result = 1;

    index &= 0x7fffffff;
    if (index < context->numUserDefinedRenderMethods && (method & 0xfeefffff) <= 0x7fffffff)
        context->userDefinedRenderMethods[index] = method;
    else
        result = -8212;
    return result;
}
