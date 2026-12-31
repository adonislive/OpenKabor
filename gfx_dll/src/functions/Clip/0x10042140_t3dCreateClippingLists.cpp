/* 0x10042140 _t3dCreateClippingLists: gives the render context the lists that polygons are clipped in, for "count" points. Gives 1. The
   numbers below 0 are for no memory, but t3dAllocateMemory 0x10081140 never gives 0 for less than 100 MB (it ends the program when memory
   runs out), so they never come. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
/* One return at the end, with the result in a variable: only so the DLL's code comes out (it keeps the 1 in a register). */
#include "T3ddev.h"
#include "Render.h"

int _t3dCreateClippingLists(T3D_RENDERCONTEXT* context, int count)
{
    int result = 1;

    context->maxClipVertices = count;
    context->clipDistances = t3dAllocateMemory(count * 0x18);     /* six rows, one for each plane of the view, of one float for each point */
    if (!context->clipDistances) {
        context->maxClipVertices = 0;
        result = -1;
    } else {
        context->clipVertA = (T3DPoint*)t3dAllocateMemory(count * sizeof(T3DPoint));
        if (!context->clipVertA) {
            context->maxClipVertices = 0;
            result = -2;
        } else {
            context->clipVertB = (T3DPoint*)t3dAllocateMemory(count * sizeof(T3DPoint));
            if (!context->clipVertB) {
                context->maxClipVertices = 0;
                result = -3;
            } else {
                context->clipVertWorld = (T3DPoint*)t3dAllocateMemory(count * sizeof(T3DPoint));
                if (!context->clipVertWorld) {
                    context->maxClipVertices = 0;
                    result = -4;
                }
            }
        }
    }
    return result;
}
