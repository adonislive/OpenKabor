// COMPILE_FLAGS: /O2
/* 0x10004b00 s3dCollideMovingSphereWithDMEdge: a moving sphere against the edge from `from` to `to`, as a cylinder round it; past its
   ends, the point `from` (s3dCollideMovingSphereWithVertex 0x10003c80). 1 if it became the nearest hit. The names are the Mac client's.
   s3dCollideMovingSphereWithEdge 0x10003e00 is the same code for an EDGE (T3D_EDGE: its point is *vertex1, its length `length`, 1 / its length
   `inverseLength`).
   What the bytes need: the point touched copied member by member where the sphere starts inside (as a whole struct its x goes through
   memory), `inside` set first there, one variable for the first sum and the distance and one for the way's scale and the hit but not
   for `facing`, the brackets in `along`, the last product's brackets, and one ending for both ways to scale the normal. */
#include "s3dcoll.h"

int __cdecl s3dCollideMovingSphereWithVertex(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* point);      /* 0x10003c80 */

int __cdecl s3dCollideMovingSphereWithDMEdge(S3D_COLLSPHERE_INFO* sphere, T3D_XYZ* from, T3D_XYZ* to)   /* 0x10004b00 */
{
    T3D_XYZ way, normal, rel, cross, point;
    /* distance: how far the center goes until it touches; hit: first 1 / the edge's length, then that distance as a part of its way, 0..1;
       along: where on the edge */
    float d, scale, length, distance, hit, along, facing;
    int inside;

    way.x = to->x - from->x;
    way.y = to->y - from->y;
    way.z = to->z - from->z;
    normal.x = sphere->direction.y * way.z - sphere->direction.z * way.y;
    normal.y = -(sphere->direction.x * way.z - sphere->direction.z * way.x);
    normal.z = sphere->direction.x * way.y - sphere->direction.y * way.x;
    d = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (d > 0.0f) {
        scale = t3dFloatInvSqrt(d);
        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
        rel.x = sphere->start.x - from->x;
        rel.y = sphere->start.y - from->y;
        rel.z = sphere->start.z - from->z;
        d = rel.x * normal.x + rel.y * normal.y + rel.z * normal.z;
        if (d < sphere->radius && d > -sphere->radius) {
            hit = t3dFloatInvSqrt(way.x * way.x + way.y * way.y + way.z * way.z);
            way.x *= hit;
            way.y *= hit;
            way.z *= hit;
            length = 1.0f / hit;
            cross.x = rel.y * way.z - rel.z * way.y;
            cross.y = -(rel.x * way.z - rel.z * way.x);
            cross.z = rel.x * way.y - rel.y * way.x;
            distance = -((cross.x * normal.x + cross.y * normal.y + cross.z * normal.z) * length * scale);
            cross.x = normal.y * way.z - normal.z * way.y;
            cross.y = -(normal.x * way.z - normal.z * way.x);
            cross.z = normal.x * way.y - normal.y * way.x;
            facing = cross.x * sphere->direction.x + cross.y * sphere->direction.y + cross.z * sphere->direction.z;
            if (facing < 0.0f
                && cross.x * sphere->start.x + cross.y * sphere->start.y
                    + cross.z * sphere->start.z - cross.x * from->x - cross.y * from->y
                    - cross.z * from->z > 0.0f) {
                distance += t3dFloatSqrt(sphere->radius * sphere->radius - d * d) / facing;
                hit = distance * sphere->invLength;
                if (hit < sphere->hitFraction) {
                    if (hit >= 0.0f) {
                        point.x = distance * sphere->direction.x + sphere->start.x;
                        point.y = distance * sphere->direction.y + sphere->start.y;
                        point.z = distance * sphere->direction.z + sphere->start.z;
                        inside = 0;
                    } else {
                        inside = 1;
                        hit = 0.0f;
                        point.x = sphere->start.x;
                        point.y = sphere->start.y;
                        point.z = sphere->start.z;
                    }
                    d = -(way.x * from->x + way.y * from->y + way.z * from->z);
                    along = (point.x * way.x + point.y * way.y + point.z * way.z) + d;
                    if (along > 0.0f && along < length) {
                        sphere->hitNormal.x = point.x - from->x;
                        sphere->hitNormal.y = point.y - from->y;
                        sphere->hitNormal.z = point.z - from->z;
                        d = sphere->hitNormal.x * way.x + sphere->hitNormal.y * way.y
                            + sphere->hitNormal.z * way.z;
                        sphere->hitNormal.x -= d * way.x;
                        sphere->hitNormal.y -= d * way.y;
                        sphere->hitNormal.z -= d * way.z;
                        if (!inside) {
                            sphere->hitNormal.x *= sphere->invRadius;
                            sphere->hitNormal.y *= sphere->invRadius;
                            sphere->hitNormal.z = (sphere->hitNormal.z) * sphere->invRadius;
                        } else {
                            d = sphere->hitNormal.x * sphere->hitNormal.x + sphere->hitNormal.y * sphere->hitNormal.y
                                + sphere->hitNormal.z * sphere->hitNormal.z;
                            scale = t3dFloatInvSqrt(d);
                            sphere->hitNormal.x *= scale;
                            sphere->hitNormal.y *= scale;
                            sphere->hitNormal.z *= scale;
                        }
                        sphere->hitFraction = hit;
                        return 1;
                    }
                }
            }
            return s3dCollideMovingSphereWithVertex(sphere, from);
        }
    }
    return 0;
}
