// COMPILE_FLAGS: /O2
/* 0x10001b60 s3dReorientActorFromCollision: tilts an actor to the surface it last hit, by its surfacePitchType: 0 leaves it as
   it is, 1 (or nothing hit) sets it level, 2 sets only its pitch from the surface, 3 its pitch and its roll. Gives 1, 0 for
   surfacePitchType 0, -1 for another number when something was hit (named as in the Mac and PPC clients,
   updateActorOrientationAfterCollision here before).
   The side is the surface normal across the way it looks, the slope up along it is the side across the normal. The bytes need: the
   normal copied field by field (a whole copy goes through `add ecx, 0x20`); the way it looks as a Vector `dir`, and the slope's height
   kept in dir's z (a vector of its own shares the normal's z slot); the square root in its own variable before the arctangent. */
#include "Actor.h"
#include "s3dcoll.h"

float t3dFloatFastSine(float angle);                                                    /* 0x1007c110 */
float t3dFloatFastCosine(float angle);                                                  /* 0x1007c1a0 */
float t3dAngleArcTangentFloat(float y, float x, int* exact);                            /* 0x1007be70 */
int __cdecl t3dSetActorLocation(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, T3D_LOCATION* location);   /* 0x1000d360 */

int __cdecl s3dReorientActorFromCollision(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, S3D_COLLISION* collision)
    /* 0x10001b60 */
{
    T3D_LOCATION location;
    T3D_XYZ normal, side, dir;
    float length, cosine;
    int exact;

    if (!actor->surfacePitchType)
        return 0;
    location = actor->location;
    if (!collision->object) {
        location.pitch = 0.0f;
        location.roll = 0.0f;
    } else switch (actor->surfacePitchType) {
    case 1:
        location.pitch = 0.0f;
        location.roll = 0.0f;
        break;
    case 2:
        normal.x = collision->normal.x;
        normal.y = collision->normal.y;
        normal.z = collision->normal.z;
        dir.x = t3dFloatFastCosine(location.heading);
        dir.y = t3dFloatFastSine(location.heading);
        side.x = -(dir.y * normal.z);
        side.y = -(-dir.x * normal.z);
        side.z = dir.y * normal.x - dir.x * normal.y;
        length = side.x * side.x + side.y * side.y + side.z * side.z;
        if (length != 0.0f) {
            length = t3dFloatInvSqrt(length);
            side.x *= length;
            side.y *= length;
            side.z *= length;
        }
        dir.z = side.x * normal.y - side.y * normal.x;
        if (dir.z != 0.0f) {
            cosine = t3dFloatSqrt(1.0f - dir.z * dir.z);
            location.pitch = t3dAngleArcTangentFloat(dir.z, cosine, &exact);
        } else
            location.pitch = 0.0f;
        location.roll = 0.0f;
        break;
    case 3:
        normal.x = collision->normal.x;
        normal.y = collision->normal.y;
        normal.z = collision->normal.z;
        dir.x = t3dFloatFastCosine(location.heading);
        dir.y = t3dFloatFastSine(location.heading);
        side.x = -(dir.y * normal.z);
        side.y = -(-dir.x * normal.z);
        side.z = dir.y * normal.x - dir.x * normal.y;
        length = side.x * side.x + side.y * side.y + side.z * side.z;
        if (length != 0.0f) {
            length = t3dFloatInvSqrt(length);
            side.x *= length;
            side.y *= length;
            side.z *= length;
        }
        dir.z = side.x * normal.y - side.y * normal.x;
        if (dir.z != 0.0f) {
            cosine = t3dFloatSqrt(1.0f - dir.z * dir.z);
            location.pitch = t3dAngleArcTangentFloat(dir.z, cosine, &exact);
        } else
            location.pitch = 0.0f;
        if (side.z != 0.0f) {
            cosine = t3dFloatSqrt(1.0f - side.z * side.z);
            location.roll = t3dAngleArcTangentFloat(side.z, cosine, &exact);
        } else
            location.roll = 0.0f;
        break;
    default:
        return -1;
    }
    t3dSetActorLocation(world, actor, &location);
    return 1;
}
