// 0x1005f340 t3dSetRenderContextMMXEnabled: sets whether the context may use MMX. Gives 0, or -49858 when it may but the processor has none.
// COMPILE_FLAGS: /O2
#include "Render.h"

int t3dSetRenderContextMMXEnabled(T3D_RENDERCONTEXT* context, int bEnable)
{
    if (bEnable) {
        if (isMMXSupported()) {
            context->bMMXEnabled = 1;
            return 0;
        }
        context->bMMXEnabled = 0;
        return -49858;
    }
    context->bMMXEnabled = 0;
    return 0;
}
