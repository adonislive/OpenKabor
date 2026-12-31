/* 0x10043b50 _t3dDestroyDagStack: frees what _t3dCreateDagStack 0x10043b10 made. Gives 1. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "Render.h"

extern "C" void t3dFreeMemory(void* memory);               /* 0x100813a0 */

int _t3dDestroyDagStack(T3D_RENDERCONTEXT* context)
{
    context->maxDagStackEntries = 0;
    if (context->dagStack) {
        t3dFreeMemory(context->dagStack);
        context->dagStack = NULL;
    }
    return 1;
}
