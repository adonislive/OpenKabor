/* 0x10041f90 s3dSetActorFrustum: the far end of the space that actors are drawn in, camera->actorYon in front of the camera. Sets only
   three far corners of the frustum (4, 5 and 7) and the plane through them (5); its caller, t3dRenderPartialScene 0x1005fa20, uses no
   more than that plane. The name is the Mac client's, whose function is called at the same place. x and y are first the far end's half
   width and height and then each corner's place: the DLL reads corner 5's x back from the frustum but still has y.
   The parentheses make no code, but each pair counts as a step for the compiler's scheduler, and where its stretch of 81 steps ends
   decides how early the call's arguments are pushed. */
// COMPILE_FLAGS: /O2
#include <math.h>
#include "T3ddev.h"
extern "C" {
#include "Geom.h"
}

extern "C" void calculatePlaneEquation(Plane* plane, T3D_XYZ* a, T3D_XYZ* b, T3D_XYZ* c);   /* 0x10041d10 */

extern "C" void s3dSetActorFrustum(T3D_CAMERA* camera, Frustum* frustum)
{
    float slope;
    float x, y, z;

    slope = (float)tan(camera->halfViewAngle * 0.012271846644580364f);     /* 2 pi / 512 */
    x = (slope * camera->actorYon);
    y = x / camera->aspectRatio;
    frustum->corners[4].x = -x;
    frustum->corners[4].y = y;
    frustum->corners[4].z = camera->actorYon;
    frustum->corners[5].x = x;
    frustum->corners[5].y = y;
    frustum->corners[5].z = camera->actorYon;
    frustum->corners[7].x = -x;
    frustum->corners[7].y = -y;
    frustum->corners[7].z = camera->actorYon;
    x = frustum->corners[4].x;
    y = frustum->corners[4].y;
    z = frustum->corners[4].z;
    frustum->corners[4].x = (x * camera->worldToEye[0][0]) + (y * camera->worldToEye[0][1]) + (z * camera->worldToEye[0][2]) + camera->position.x;
    frustum->corners[4].y = (x * camera->worldToEye[1][0]) + (y * camera->worldToEye[1][1]) + (z * camera->worldToEye[1][2]) + camera->position.y;
    frustum->corners[4].z = (x * camera->worldToEye[2][0]) + (y * camera->worldToEye[2][1]) + (z * camera->worldToEye[2][2]) + camera->position.z;
    x = frustum->corners[5].x;
    y = frustum->corners[5].y;
    z = frustum->corners[5].z;
    frustum->corners[5].x = (x * camera->worldToEye[0][0]) + (y * camera->worldToEye[0][1]) + (z * camera->worldToEye[0][2]) + camera->position.x;
    frustum->corners[5].y = (x * camera->worldToEye[1][0]) + (y * camera->worldToEye[1][1]) + (z * camera->worldToEye[1][2]) + camera->position.y;
    frustum->corners[5].z = (x * camera->worldToEye[2][0]) + (y * camera->worldToEye[2][1]) + (z * camera->worldToEye[2][2]) + camera->position.z;
    x = frustum->corners[7].x;
    y = frustum->corners[7].y;
    z = frustum->corners[7].z;
    frustum->corners[7].x = (x * camera->worldToEye[0][0]) + (y * camera->worldToEye[0][1]) + (z * camera->worldToEye[0][2]) + camera->position.x;
    frustum->corners[7].y = (x * camera->worldToEye[1][0]) + (y * camera->worldToEye[1][1]) + (z * camera->worldToEye[1][2]) + camera->position.y;
    frustum->corners[7].z = (x * camera->worldToEye[2][0]) + (y * camera->worldToEye[2][1]) + (z * camera->worldToEye[2][2]) + camera->position.z;
    calculatePlaneEquation(&frustum->planes[5], &frustum->corners[7], &frustum->corners[4], &frustum->corners[5]);
}
