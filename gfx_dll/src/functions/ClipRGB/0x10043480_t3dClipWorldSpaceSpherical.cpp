/* 0x10043480 _t3dClipWorldSpaceSpherical: tests a sphere in the world against the six planes of a view. Gives -1 when it is all outside one
   of them, else one bit for each plane that cuts it: 1, 2, 4, 8 the four sides, 0x10 the near and 0x20 the far one, as in
   context->clipFlags; 0: all of it is inside. Near an edge of the view a sphere can be outside and still get bits. The name is as in the
   Mac symbols. */
// COMPILE_FLAGS: /O2
#include "ClipRGB.h"

int _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius)
{
    int planes = 0;
    int bit = 1;
    unsigned int i;
    float distance;

    for (i = 0; i < 6; i++) {
        distance = frustum->planes[i].normal.x * center->x + frustum->planes[i].normal.y * center->y +
                   frustum->planes[i].normal.z * center->z - frustum->planes[i].distance;
        if (distance < -radius)
            return -1;
        if (distance < radius)
            planes |= bit;
        bit <<= 1;
    }
    return planes;
}
