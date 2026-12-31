// COMPILE_FLAGS: /O2
/* 0x10003930 s3dCullMovingSphereWithSphere (named as in the PPC client, checkSphereSphereProximity here before): a
   moving sphere against a sphere, as s3dCullRayWithSphere 0x10007e20 for a ray: 1 if they touch where it starts or it hits the
   sphere nearer than its nearest hit so far, 2 if its line misses, 0 if it moves away or the hit is farther. */
#include "s3dcoll.h"

int __cdecl s3dCullMovingSphereWithSphere(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* center, float radius)   /* 0x10003930 */
{
    T3D_XYZ delta;
    /* c: below 0 they touch already; b: below 0 it moves toward the center; d: what the root is taken of, then the distance */
    float b, c, d;

    radius += sphere->radius;
    delta.x = sphere->start.x - center->x;
    delta.y = sphere->start.y - center->y;
    delta.z = sphere->start.z - center->z;
    c = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z - radius * radius;
    if (c > 0.0f) {
        b = delta.x * sphere->direction.x + delta.y * sphere->direction.y + delta.z * sphere->direction.z;
        if (b < 0.0f) {
            d = b * b - c;
            if (d > 0.0f) {
                d = -(t3dFloatSqrt(d) + b);
                if (d * sphere->invLength >= sphere->hitFraction)
                    return 0;
            } else
                return 2;
        } else
            return 0;
    }
    return 1;
}
