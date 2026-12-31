/* 0x1007d7e0 t3dSlerpQuaternions: the turn that is `part` of the way (0 to 1) from one quaternion of length 1 to another, the short way
   round and at a nearly even speed: the angle between the two is rounded down to a whole number (512 to the circle). When the two are
   very close, it just mixes their numbers. `result` may be one of the two. The last branch, for two that are opposite, is never reached:
   `end` is always the nearer of the two signs. The arctangent is called as (sine, cosine, flag); the flag is not read. */
#include "Quatern.h"

void t3dSlerpQuaternions(T3D_QUATERNION* from, T3D_QUATERNION* to, float part, T3D_QUATERNION* result)
{
    T3D_QUATERNION end, sum, difference;
    float cosine, angle, sine, scale0, scale1;
    int exact;

    if (from->w == to->w && from->x == to->x && from->y == to->y && from->z == to->z) {
        *result = *from;
        return;
    }
    difference.w = from->w - to->w;
    difference.x = from->x - to->x;
    difference.y = from->y - to->y;
    difference.z = from->z - to->z;
    sum.w = from->w + to->w;
    sum.x = from->x + to->x;
    sum.y = from->y + to->y;
    sum.z = from->z + to->z;
    if (difference.w * difference.w + difference.x * difference.x + difference.y * difference.y + difference.z * difference.z
            <= sum.w * sum.w + sum.x * sum.x + sum.y * sum.y + sum.z * sum.z) {
        end = *to;
    } else {
        end.w = -to->w;
        end.x = -to->x;
        end.y = -to->y;
        end.z = -to->z;
    }
    cosine = from->w * end.w + from->x * end.x + from->y * end.y + from->z * end.z;
    if (cosine + 1.0f > 0.0001f) {
        if (1.0f - cosine > 0.0001f) {
            sine = t3dFloatSqrt(1.0f - cosine * cosine);
            angle = t3dAngleArcTangentFloat(sine, cosine, &exact);
            sine = t3dFloatSine(angle);
            scale0 = t3dFloatSine((1.0f - part) * angle) / sine;
            scale1 = t3dFloatSine(part * angle) / sine;
        } else {
            scale0 = 1.0f - part;
            scale1 = part;
        }
        result->w = scale0 * from->w + scale1 * end.w;
        result->x = scale0 * from->x + scale1 * end.x;
        result->y = scale0 * from->y + scale1 * end.y;
        result->z = scale0 * from->z + scale1 * end.z;
    } else {
        end.w = from->z;
        end.x = -from->y;
        end.y = from->x;
        end.z = -from->w;
        scale0 = t3dFloatSine((1.0f - part) * 128.0f);
        scale1 = t3dFloatSine(part * 128.0f);
        result->w = end.w;
        result->x = scale0 * from->x + scale1 * end.x;
        result->y = scale0 * from->y + scale1 * end.y;
        result->z = scale0 * from->z + scale1 * end.z;
    }
}
