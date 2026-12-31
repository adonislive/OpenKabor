/* 0x100434f0 _s3dClipWorldSpaceSphericalWithFarPlane: tests a sphere against the far plane of a view: -1 when it is beyond it, else 0.
   The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "ClipRGB.h"

int _s3dClipWorldSpaceSphericalWithFarPlane(Frustum* frustum, T3D_XYZ* center, float radius)
{
    float distance = frustum->planes[5].normal.x * center->x + frustum->planes[5].normal.y * center->y +
                     frustum->planes[5].normal.z * center->z - frustum->planes[5].distance;

    if (distance < -radius)
        return -1;
    return 0;
}
