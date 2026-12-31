// COMPILE_FLAGS: /O2
/* 0x100037a0 s3dCollideMovingSphereWithSphere (named as in the Mac and PPC clients, checkSphereSphereIntersection here before): a
   moving sphere against a sphere, as s3dCollideRayWithSphere 0x10007d40 for a ray: if they touch nearer than its nearest hit so
   far, that hit (0 if they touch where it starts) becomes the nearest, with the normal from the sphere's center to the moving one's
   there, and 1 is returned; 2 if its line misses, 0 if it moves away or the hit is farther. */
#include "s3dcoll.h"

int __cdecl s3dCollideMovingSphereWithSphere(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* center, float radius)   /* 0x100037a0 */
{
    float dx = sphere->start.x - center->x;
    float dy = sphere->start.y - center->y;
    float dz = sphere->start.z - center->z;
    float b = dx * sphere->direction.x + dy * sphere->direction.y + dz * sphere->direction.z;
    /* b: below 0 it moves toward the center; r: both radii; d: what the root is taken of, then how far along the hit is, 0..1 */
    float r, d, distance, scale;

    if (b < 0.0f) {
        r = radius + sphere->radius;
        d = b * b - (dx * dx + dy * dy + dz * dz - r * r);
        if (d > 0.0f) {
            distance = -(t3dFloatSqrt(d) + b);
            d = distance * sphere->invLength;
            if (d < sphere->hitFraction) {
                if (d >= 0.0f) {
                    sphere->hitFraction = d;
                    sphere->hitNormal.x = distance * sphere->direction.x + sphere->start.x - center->x;
                    sphere->hitNormal.y = distance * sphere->direction.y + sphere->start.y - center->y;
                    sphere->hitNormal.z = distance * sphere->direction.z + sphere->start.z - center->z;
                    scale = 1.0f / r;
                    sphere->hitNormal.x *= scale;
                    sphere->hitNormal.y *= scale;
                    sphere->hitNormal.z *= scale;
                    return 1;
                } else {
                    sphere->hitFraction = 0.0f;
                    sphere->hitNormal.x = sphere->start.x - center->x;
                    sphere->hitNormal.y = sphere->start.y - center->y;
                    sphere->hitNormal.z = sphere->start.z - center->z;
                    d = sphere->hitNormal.x * sphere->hitNormal.x + sphere->hitNormal.y * sphere->hitNormal.y
                        + sphere->hitNormal.z * sphere->hitNormal.z;
                    scale = t3dFloatInvSqrt(d);
                    sphere->hitNormal.x *= scale;
                    sphere->hitNormal.y *= scale;
                    sphere->hitNormal.z *= scale;
                    return 1;
                }
            }
        } else
            return 2;
    }
    return 0;
}
