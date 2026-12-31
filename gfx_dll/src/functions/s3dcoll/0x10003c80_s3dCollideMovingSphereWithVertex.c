// COMPILE_FLAGS: /O2
/* 0x10003c80 s3dCollideMovingSphereWithVertex (the name is the Mac client's): a
   moving sphere against a point: if the sphere touches it nearer than its nearest hit so far, that hit (0 if it touches it where it
   starts) becomes the nearest, with the normal from the point to the sphere's center there, and 1 is returned; otherwise 0. */
/* The (float) conversion in the normal's x emits no code, but without it the compiler multiplies y and z by invRadius the other way round.
   Which of the three lines had it in the DLL's source can't be told from the bytes. */
#include "s3dcoll.h"

int __cdecl s3dCollideMovingSphereWithVertex(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* point)   /* 0x10003c80 */
{
    float dx = sphere->start.x - point->x;
    float dy = sphere->start.y - point->y;
    float dz = sphere->start.z - point->z;
    float b = dx * sphere->direction.x + dy * sphere->direction.y + dz * sphere->direction.z;
    /* b: below 0 it moves toward the point; d: what the root is taken of, then how far along the hit is, 0..1 */
    float d, distance, scale;

    if (b < 0.0f) {
        d = b * b - (dx * dx + dy * dy + dz * dz - sphere->radiusSquared);
        if (d > 0.0f) {
            distance = -(t3dFloatSqrt(d) + b);
            d = distance * sphere->invLength;
            if (d < sphere->hitFraction) {
                if (d >= 0.0f) {
                    sphere->hitFraction = d;
                    sphere->hitNormal.x = (float)(distance * sphere->direction.x) + sphere->start.x - point->x;
                    sphere->hitNormal.y = distance * sphere->direction.y + sphere->start.y - point->y;
                    sphere->hitNormal.z = distance * sphere->direction.z + sphere->start.z - point->z;
                    sphere->hitNormal.x *= sphere->invRadius;
                    sphere->hitNormal.y *= sphere->invRadius;
                    sphere->hitNormal.z *= sphere->invRadius;
                    return 1;
                }
                sphere->hitFraction = 0.0f;
                sphere->hitNormal.x = sphere->start.x - point->x;
                sphere->hitNormal.y = sphere->start.y - point->y;
                sphere->hitNormal.z = sphere->start.z - point->z;
                d = sphere->hitNormal.x * sphere->hitNormal.x + sphere->hitNormal.y * sphere->hitNormal.y
                    + sphere->hitNormal.z * sphere->hitNormal.z;
                scale = t3dFloatInvSqrt(d);
                sphere->hitNormal.x *= scale;
                sphere->hitNormal.y *= scale;
                sphere->hitNormal.z *= scale;
                return 1;
            }
        }
    }
    return 0;
}
