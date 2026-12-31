/* 0x10043b10 _t3dCreateDagStack: room in a render context for the stack of parts that the walk over a hierarchical sprite uses. Gives 1.
   The -1 is for no memory, but t3dAllocateMemory 0x10081140 never gives 0 for less than 100 MB (it ends the program when memory runs
   out), so it never comes. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
#include "Render.h"

extern "C" void* t3dAllocateMemory(unsigned int size);      /* 0x10081140 */

int _t3dCreateDagStack(T3D_RENDERCONTEXT* context, int count)
{
    context->maxDagStackEntries = count;
    context->dagStack = t3dAllocateMemory(count * 8);
    if (!context->dagStack) {
        context->maxDagStackEntries = 0;
        return -1;
    }
    return 1;
}
