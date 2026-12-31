// COMPILE_FLAGS: /O2
/* 0x10007e20 s3dCullRayWithSphere: a ray against a sphere: 1 if the ray starts inside it or hits it nearer than its nearest hit
   so far, 2 if its line misses the sphere, 0 if it points away or the hit is farther. s3dCollideRayWithRegion 0x10005a40 asks it. */
#include "s3dcoll.h"

int __cdecl s3dCullRayWithSphere(S3D_COLLRAY_INFO* ray, T3D_XYZ* center, float radius)   /* 0x10007e20 */
{
    float dx = ray->start.x - center->x;
    float dy = ray->start.y - center->y;
    float dz = ray->start.z - center->z;
    float c = dx * dx + dy * dy + dz * dz - radius * radius;
    /* c: below 0 the ray starts inside; b: below 0 it points toward the center; d: what the root is taken of, then the distance */
    float b, d;

    if (c > 0.0f) {
        b = dx * ray->direction.x + dy * ray->direction.y + dz * ray->direction.z;
        if (b < 0.0f) {
            d = b * b - c;
            if (d > 0.0f) {
                d = -(t3dFloatSqrt(d) + b);
                if (d * ray->invLength >= ray->hitFraction)
                    return 0;
            } else
                return 2;
        } else
            return 0;
    }
    return 1;
}
