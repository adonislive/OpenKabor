// COMPILE_FLAGS: /O2
/* 0x10007d40 s3dCollideRayWithSphere: a ray against a sphere: if the ray hits it nearer than its nearest hit so far, that hit (0
   if the ray starts inside), without a face, becomes the nearest and 1 is returned; 2 if its line misses the sphere, 0 if it points away or the hit
   is farther. s3dCollideRayWithRegion 0x10005a40 asks it. */
#include "s3dcoll.h"

int __cdecl s3dCollideRayWithSphere(S3D_COLLRAY_INFO* ray, T3D_XYZ* center, float radius)   /* 0x10007d40 */
{
    float dx = ray->start.x - center->x;
    float dy = ray->start.y - center->y;
    float dz = ray->start.z - center->z;
    float b = dx * ray->direction.x + dy * ray->direction.y + dz * ray->direction.z;
    /* b: below 0 it points toward the center; d: what the root is taken of, then the distance to the hit */
    float d, fraction;

    if (b < 0.0f) {
        d = b * b - (dx * dx + dy * dy + dz * dz - radius * radius);
        if (d > 0.0f) {
            d = -(t3dFloatSqrt(d) + b);
            fraction = d * ray->invLength;
            if (fraction < ray->hitFraction) {
                if (fraction >= 0.0f) {
                    ray->hitFraction = fraction;
                    ray->hitFace = 0;
                } else {
                    ray->hitFraction = 0.0f;
                    ray->hitFace = 0;
                }
                return 1;
            }
        } else
            return 2;
    }
    return 0;
}
