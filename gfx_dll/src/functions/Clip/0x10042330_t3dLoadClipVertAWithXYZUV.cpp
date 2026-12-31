/* 0x10042330 _t3dLoadClipVertAWithXYZUV: puts a polygon's points, taken by number from the list vertices, into clipVertA, the list
   that clipping starts from, with their texture places, taken from uv in order. Gives 1. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

int _t3dLoadClipVertAWithXYZUV(T3D_RENDERCONTEXT* context, T3D_XYZ* vertices, T3D_POLYGON* polygon, void* uv)
{
    T3DPoint* point = context->clipVertA;
    unsigned int* number = polygon->vertexIndexList;
    unsigned int* end = number + polygon->numVertices;
    float (*texture)[2] = (float (*)[2])uv;

    for (; number < end; number++) {
        T3D_XYZ* place = vertices + *number;

        point->x = place->x;
        point->y = place->y;
        point->z = place->z;
        point->u = (*texture)[0];
        point->v = (*texture)[1];
        texture++;
        point++;
    }
    return 1;
}
