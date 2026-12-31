/* 0x10043540 _t3dClipWorldSpaceAxial: tests a box along the axes, given by its least and its greatest corner, against the six planes of a
   view: -1 when it is outside, else one bit for each plane that cuts it. The name is as in the Mac symbols.
   The brackets in INSIDE count, three pairs in all: two round the sum and one round the whole. They make no code, but with
   0, 1, 2, 4 or 6 pairs the three products are added in another order in one of the loops (measured). Using frustum
   without the copy in view does the same (measured). */
// COMPILE_FLAGS: /O2
#include "ClipRGB.h"

/* how far the corner x, y, z is inside a plane */
#define INSIDE(plane) /* 0x10043540 */ \
    (((plane.normal.x * x + plane.normal.y * y + plane.normal.z * z)) - plane.distance)

int _t3dClipWorldSpaceAxial(Frustum* frustum, T3D_XYZ* least, T3D_XYZ* greatest)
{
    Frustum* view = frustum;
    int bit = 1;
    int planes = 0;
    unsigned int i;
    float x, y, z;

    /* the corner that is furthest inside */
    for (i = 0; i < 6; i++) {
        x = view->planes[i].normal.x >= 0.0f ? greatest->x : least->x;
        y = view->planes[i].normal.y >= 0.0f ? greatest->y : least->y;
        z = view->planes[i].normal.z >= 0.0f ? greatest->z : least->z;
        if (INSIDE(view->planes[i]) < 0.0f)
            return -1;
    }
    /* the corner that is furthest outside */
    for (i = 0; i < 6; i++) {
        x = view->planes[i].normal.x >= 0.0f ? least->x : greatest->x;
        y = view->planes[i].normal.y >= 0.0f ? least->y : greatest->y;
        z = view->planes[i].normal.z >= 0.0f ? least->z : greatest->z;
        if (INSIDE(view->planes[i]) < 0.0f)
            planes |= bit;
        bit <<= 1;
    }
    return planes;
}
