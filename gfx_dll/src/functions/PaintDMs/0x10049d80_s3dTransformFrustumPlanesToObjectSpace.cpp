/* 0x10049d80 s3dTransformFrustumPlanesToObjectSpace (named as in the Mac and PPC clients, transformFrustumWithMatrices here before):
   copies a view frustum into another space: two of its corners (1, on the near plane, and 7, on the far one) through worldToSprite (rotation
   rows and a place), the normals of its six planes through axes (the new space's axes in the world, one in each row), and then each plane's
   distance from its new normal and one of the new corners (planes 1, 3 and 4 through corner 1, planes 0, 2 and 5 through corner 7). The
   copy's other six corners are not set. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Geom.h"
}

extern "C" void s3dTransformFrustumPlanesToObjectSpace(Frustum* from, float worldToSprite[4][3], float axes[3][3], Frustum* to)
{
    float x, y, z;
    int i;

    x = from->corners[1].x;
    y = from->corners[1].y;
    z = from->corners[1].z;
    to->corners[1].x = x * worldToSprite[0][0] + y * worldToSprite[1][0] + z * worldToSprite[2][0] + worldToSprite[3][0];
    to->corners[1].y = x * worldToSprite[0][1] + y * worldToSprite[1][1] + z * worldToSprite[2][1] + worldToSprite[3][1];
    to->corners[1].z = x * worldToSprite[0][2] + y * worldToSprite[1][2] + z * worldToSprite[2][2] + worldToSprite[3][2];
    x = from->corners[7].x;
    y = from->corners[7].y;
    z = from->corners[7].z;
    to->corners[7].x = x * worldToSprite[0][0] + y * worldToSprite[1][0] + z * worldToSprite[2][0] + worldToSprite[3][0];
    to->corners[7].y = x * worldToSprite[0][1] + y * worldToSprite[1][1] + z * worldToSprite[2][1] + worldToSprite[3][1];
    to->corners[7].z = x * worldToSprite[0][2] + y * worldToSprite[1][2] + z * worldToSprite[2][2] + worldToSprite[3][2];
    for (i = 0; i < 6; i++) {
        x = from->planes[i].normal.x;
        y = from->planes[i].normal.y;
        z = from->planes[i].normal.z;
        to->planes[i].normal.x = x * axes[0][0] + y * axes[0][1] + z * axes[0][2];
        to->planes[i].normal.y = x * axes[1][0] + y * axes[1][1] + z * axes[1][2];
        to->planes[i].normal.z = x * axes[2][0] + y * axes[2][1] + z * axes[2][2];
    }
    to->planes[4].distance = to->planes[4].normal.x * to->corners[1].x
        + to->planes[4].normal.y * to->corners[1].y + to->planes[4].normal.z * to->corners[1].z;
    to->planes[1].distance = to->planes[1].normal.x * to->corners[1].x
        + to->planes[1].normal.y * to->corners[1].y + to->planes[1].normal.z * to->corners[1].z;
    to->planes[3].distance = to->planes[3].normal.x * to->corners[1].x
        + to->planes[3].normal.y * to->corners[1].y + to->planes[3].normal.z * to->corners[1].z;
    to->planes[5].distance = to->planes[5].normal.x * to->corners[7].x
        + to->planes[5].normal.y * to->corners[7].y + to->planes[5].normal.z * to->corners[7].z;
    to->planes[0].distance = to->planes[0].normal.x * to->corners[7].x
        + to->planes[0].normal.y * to->corners[7].y + to->planes[0].normal.z * to->corners[7].z;
    to->planes[2].distance = to->planes[2].normal.x * to->corners[7].x
        + to->planes[2].normal.y * to->corners[7].y + to->planes[2].normal.z * to->corners[7].z;
}
