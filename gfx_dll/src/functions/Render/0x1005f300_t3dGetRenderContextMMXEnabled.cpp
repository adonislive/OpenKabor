// 0x1005f300 t3dGetRenderContextMMXEnabled: whether the context may use MMX. t3dCreateRenderContext 0x1005ec10 sets it when the processor has it.
// Only this function reads it.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dGetRenderContextMMXEnabled(T3D_RENDERCONTEXT* context)
{
    return context->bMMXEnabled;
}
