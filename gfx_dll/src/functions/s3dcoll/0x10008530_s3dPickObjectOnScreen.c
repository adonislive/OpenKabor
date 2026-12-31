// COMPILE_FLAGS: /O2
/* 0x10008530 s3dPickObjectOnScreen: what a camera sees at a point of the screen: a ray from the camera through that point, as far
   as its far plane, through the world; what it hits first, or 0. screenX and screenY: in pixels from the upper left corner. With
   second 1 and something not an actor (0x18) hit, or nothing, a second ray test with s3dSphereDefaultViewActorFilter, which hits an
   actor's bounding sphere; then what that one hits, or 0. */
#include "World.h"
#include "Zoneapi.h"
#include "Mfloat.h"
#include "s3dcoll.h"
#include "Camera.h"

int __cdecl _t3dComputeWorldToEyeCoefficients(CollisionContext* context, T3D_CAMERA* camera);    /* 0x1005f670 */
int __cdecl s3dDefaultViewActorFilter(T3D_ACTORINSTANCE* actor, unsigned long* data);                         /* 0x100084b0 */
int __cdecl s3dSphereDefaultViewActorFilter(T3D_ACTORINSTANCE* actor, unsigned long* data);                   /* 0x100084c0 */
int __cdecl s3dPickingRenderMethodFilter(T3D_ACTORINSTANCE* actor, unsigned long method, unsigned long* data); /* 0x100084e0 */

/* the DLL has one copy of the second test, which both branches jump to; the compiler copies it into each only in a file's first function */
__inline void notFirst(void) { }
extern void notFirst(void);

T3D_OBJECT* __cdecl s3dPickObjectOnScreen(T3D_WORLD* world, CollisionContext* context, T3D_CAMERA* camera,
    unsigned long* data, unsigned int screenX, unsigned int screenY, int second)   /* 0x10008530 */
{
    S3D_RAYCOLLISION collision;
    T3D_XYZ start, end, direction;
    float halfWidth, halfHeight, tangent, x, y, scale;

    halfWidth = (float)camera->renderBufferWidth * 0.5f;
    halfHeight = (float)camera->renderBufferHeight * 0.5f;
    tangent = t3dg_pMathVars->arcTanTree[(unsigned int)camera->halfViewAngle & 0x1ff].cotangent;
    x = ((float)screenX - halfWidth + 0.5f) / (halfWidth * tangent);
    y = (halfHeight - 0.5f - (float)screenY) / (halfHeight * tangent * camera->aspectRatio);
    if (_t3dComputeWorldToEyeCoefficients(context, camera) >= 0) {
        direction.x = x * context->worldToEye[0][0] + y * context->worldToEye[0][1] + context->worldToEye[0][2];
        direction.y = x * context->worldToEye[1][0] + y * context->worldToEye[1][1] + context->worldToEye[1][2];
        direction.z = x * context->worldToEye[2][0] + y * context->worldToEye[2][1] + context->worldToEye[2][2];
        scale = t3dFloatInvSqrt(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
        direction.x *= scale;
        direction.y *= scale;
        direction.z *= scale;
        start = camera->position;
        end.x = direction.x * camera->yon + camera->position.x;
        end.y = direction.y * camera->yon + camera->position.y;
        end.z = direction.z * camera->yon + camera->position.z;
        if (s3dCollideRaySegmentWithWorldEx(world, context, &start, &end, 0, 1, 1, s3dDefaultViewActorFilter, s3dPickingRenderMethodFilter, data,
            &collision)) {
            if (second == 1 && collision.actor->type != 0x18)
                return s3dCollideRaySegmentWithWorldEx(world, context, &start, &end, 0, 1, 1, s3dSphereDefaultViewActorFilter,
                    s3dPickingRenderMethodFilter, data, &collision) ? (T3D_OBJECT*)collision.actor : 0;
            return (T3D_OBJECT*)collision.actor;
        }
        if (second == 1)
            return s3dCollideRaySegmentWithWorldEx(world, context, &start, &end, 0, 1, 1, s3dSphereDefaultViewActorFilter,
                    s3dPickingRenderMethodFilter, data, &collision) ? (T3D_OBJECT*)collision.actor : 0;
    }
    return 0;
}
