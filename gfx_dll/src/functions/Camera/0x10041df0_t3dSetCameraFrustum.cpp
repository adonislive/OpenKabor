/* 0x10041df0 t3dSetCameraFrustum: the space a camera sees, as eight corners in the world (first the four on the near plane) and
   its six planes. The parentheses in the three rows make no code, but each pair counts as a step for the compiler, and the order in
   which it loads the products changes with them. */
// COMPILE_FLAGS: /O2
#include <math.h>
#include "T3ddev.h"
extern "C" {
#include "Geom.h"
}

extern "C" void calculatePlaneEquation(Plane* plane, T3D_XYZ* a, T3D_XYZ* b, T3D_XYZ* c);   /* 0x10041d10 */

extern "C" void t3dSetCameraFrustum(T3D_CAMERA* camera, Frustum* frustum)
{
    float slope, side, up;
    float x, y, z;
    T3D_XYZ* corner;
    int i;

    slope = (float)tan(camera->halfViewAngle * 0.012271846644580364f);     /* 2 pi / 512 */
    side = slope * camera->hither;
    up = side / camera->aspectRatio;
    frustum->corners[0].x = -side;
    frustum->corners[0].y = up;
    frustum->corners[0].z = camera->hither;
    frustum->corners[1].x = side;
    frustum->corners[1].y = up;
    frustum->corners[1].z = camera->hither;
    frustum->corners[2].x = side;
    frustum->corners[2].y = -up;
    frustum->corners[2].z = camera->hither;
    frustum->corners[3].x = -side;
    frustum->corners[3].y = -up;
    frustum->corners[3].z = camera->hither;
    side = slope * camera->yon;
    up = side / camera->aspectRatio;
    frustum->corners[4].x = -side;
    frustum->corners[4].y = up;
    frustum->corners[4].z = camera->yon;
    frustum->corners[5].x = side;
    frustum->corners[5].y = up;
    frustum->corners[5].z = camera->yon;
    frustum->corners[6].x = side;
    frustum->corners[6].y = -up;
    frustum->corners[6].z = camera->yon;
    frustum->corners[7].x = -side;
    frustum->corners[7].y = -up;
    frustum->corners[7].z = camera->yon;
    for (i = 0; i < 8; i++) {
        x = frustum->corners[i].x;
        y = frustum->corners[i].y;
        z = frustum->corners[i].z;
        frustum->corners[i].x = (x * camera->worldToEye[0][0]) + y * camera->worldToEye[0][1] + z * camera->worldToEye[0][2] + camera->position.x;
        frustum->corners[i].y = x * camera->worldToEye[1][0] + (y * camera->worldToEye[1][1]) + (z * camera->worldToEye[1][2]) + camera->position.y;
        frustum->corners[i].z = (x * camera->worldToEye[2][0]) + (y * camera->worldToEye[2][1]) + (z * camera->worldToEye[2][2]) + camera->position.z;
    }
    calculatePlaneEquation(&frustum->planes[4], &frustum->corners[2], &frustum->corners[1], &frustum->corners[0]);
    calculatePlaneEquation(&frustum->planes[1], &frustum->corners[0], &frustum->corners[1], &frustum->corners[5]);
    calculatePlaneEquation(&frustum->planes[3], &frustum->corners[1], &frustum->corners[2], &frustum->corners[6]);
    calculatePlaneEquation(&frustum->planes[0], &frustum->corners[2], &frustum->corners[3], &frustum->corners[7]);
    calculatePlaneEquation(&frustum->planes[2], &frustum->corners[3], &frustum->corners[0], &frustum->corners[4]);
    calculatePlaneEquation(&frustum->planes[5], &frustum->corners[7], &frustum->corners[4], &frustum->corners[5]);
}
