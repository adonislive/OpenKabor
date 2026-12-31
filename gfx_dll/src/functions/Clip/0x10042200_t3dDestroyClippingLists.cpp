/* 0x10042200 _t3dDestroyClippingLists: frees the render context's clipping lists. Gives 1. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "Render.h"

int _t3dDestroyClippingLists(T3D_RENDERCONTEXT* context)
{
    context->maxClipVertices = 0;
    if (context->clipDistances) {
        t3dFreeMemory(context->clipDistances);
        context->clipDistances = NULL;
    }
    if (context->clipVertA) {
        t3dFreeMemory(context->clipVertA);
        context->clipVertA = NULL;
    }
    if (context->clipVertB) {
        t3dFreeMemory(context->clipVertB);
        context->clipVertB = NULL;
    }
    if (context->clipVertWorld) {
        t3dFreeMemory(context->clipVertWorld);
        context->clipVertWorld = NULL;
    }
    return 1;
}
