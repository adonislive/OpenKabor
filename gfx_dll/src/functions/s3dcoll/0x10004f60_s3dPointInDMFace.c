// COMPILE_FLAGS: /O2
/* 0x10004f60 s3dPointInDMFace: whether a point in a face's plane lies inside the face. The face is looked at along the axis its flags
   name (4: x, 8: y, neither: z), from the side its normal points to; a point on the outer side of one of the three edges (c to a, a to
   b, b to c) is outside. 1 inside, 0 outside. The name is the Mac client's. The brackets inside the tests decide which factor is loaded
   first: a test's own brackets decide its own code, and shift the tests after it. */
#include "Dmsprite.h"
#include "s3dcoll.h"

int __cdecl s3dPointInDMFace(T3D_XYZ* point, unsigned long flags, S3D_PLANE* plane, T3D_XYZ* a, T3D_XYZ* b,
    T3D_XYZ* c)   /* 0x10004f60 */
{
    if (flags & 4) {
        if (plane->normal.x > 0.0f) {
            if (((((point->y - c->y)) * (a->z - c->z)) - (((((point->z - c->z))) * (((a->y - c->y)))))) < 0.0f)
                return 0;
            if ((point->y - a->y) * (b->z - a->z) - (point->z - a->z) * (b->y - a->y) < 0.0f)
                return 0;
            if ((((point->y - b->y)) * (c->z - b->z) - ((point->z - b->z)) * (c->y - b->y)) < 0.0f)
                return 0;
        } else {
            if ((c->z - a->z) * (point->y - c->y) - (point->z - c->z) * (c->y - a->y) < 0.0f)
                return 0;
            if ((a->z - b->z) * (point->y - a->y) - (point->z - a->z) * (a->y - b->y) < 0.0f)
                return 0;
            if ((((b->z - c->z)) * (point->y - b->y) - ((point->z - b->z)) * (b->y - c->y)) < 0.0f)
                return 0;
        }
    } else if (flags & 8) {
        if (plane->normal.y > 0.0f) {
            if ((point->z - c->z) * (a->x - c->x) - (a->z - c->z) * (point->x - c->x) < 0.0f)
                return 0;
            if ((point->z - a->z) * (b->x - a->x) - ((point->x - a->x)) * (b->z - a->z) < 0.0f)
                return 0;
            if (((point->z - b->z) * (c->x - b->x) - ((point->x - b->x)) * (c->z - b->z)) < 0.0f)
                return 0;
        } else {
            if ((c->x - a->x) * (point->z - c->z) - (c->z - a->z) * (point->x - c->x) < 0.0f)
                return 0;
            if ((point->z - a->z) * (a->x - b->x) - ((point->x - a->x)) * (a->z - b->z) < 0.0f)
                return 0;
            if ((((point->z) - b->z) * (b->x - c->x) - (point->x - b->x) * ((b->z - c->z))) < 0.0f)
                return 0;
        }
    } else {
        if (plane->normal.z > 0.0f) {
            if ((point->x - c->x) * (a->y - c->y) - (a->x - c->x) * (point->y - c->y) < 0.0f)
                return 0;
            if ((b->y - a->y) * (point->x - a->x) - (point->y - a->y) * (b->x - a->x) < 0.0f)
                return 0;
            if ((((point->x - b->x)) * (c->y - b->y) - (point->y - b->y) * (c->x - b->x)) < 0.0f)
                return 0;
        } else {
            if ((c->y - a->y) * (point->x - c->x) - (c->x - a->x) * (point->y - c->y) < 0.0f)
                return 0;
            if ((point->x - a->x) * (a->y - b->y) - (a->x - b->x) * (point->y - a->y) < 0.0f)
                return 0;
            if (((point->x - b->x) * (b->y - c->y) - (point->y - b->y) * (b->x - c->x)) < 0.0f)
                return 0;
        }
    }
    return 1;
}
