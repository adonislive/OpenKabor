/* 0x10042280 _t3dLoadClipVertAWithXYZ: puts a polygon's points, taken by number from the list vertices, into clipVertA, the list
   that clipping starts from. Gives 1. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

int _t3dLoadClipVertAWithXYZ(T3D_RENDERCONTEXT* context, T3D_XYZ* vertices, T3D_POLYGON* polygon)
{
    T3DPoint* point = context->clipVertA;
    unsigned int* number = polygon->vertexIndexList;
    unsigned int* end = number + polygon->numVertices;

    for (; number < end; number++) {
        T3D_XYZ* place = vertices + *number;

        point->x = place->x;
        point->y = place->y;
        point->z = place->z;
        point++;
    }
    return 1;
}
