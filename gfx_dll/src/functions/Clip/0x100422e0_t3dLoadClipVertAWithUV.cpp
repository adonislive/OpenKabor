/* 0x100422e0 _t3dLoadClipVertAWithUV: copies the texture places (u, v) of the first "count" points of clipVertWorld to clipVertA, the
   list that clipping starts from. Gives 1. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

int _t3dLoadClipVertAWithUV(T3D_RENDERCONTEXT* context, int count)
{
    T3DPoint* point = context->clipVertA;
    T3DPoint* from = context->clipVertWorld;
    T3DPoint* end = from + count;

    for (; from < end; from++) {
        point->u = from->u;
        point->v = from->v;
        point++;
    }
    return 1;
}
