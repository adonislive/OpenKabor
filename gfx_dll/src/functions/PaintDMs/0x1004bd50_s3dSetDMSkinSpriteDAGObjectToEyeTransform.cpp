/* 0x1004bd50 s3dSetDMSkinSpriteDAGObjectToEyeTransform (named as in the Mac and PPC clients, calculateTransformationMatrix here
   before): the matrix that takes a point of a DM sprite hung on a dag straight to the camera's space
   (s3dTransformDMSkinSpriteToWorldSpace2 0x1004b5f0 makes the world matrix with s3dSetDMSkinSpriteDAGObjectToWorldTransform2 0x1004c010 instead):
   each of the dag's axes, and the sprite's center offset turned by them plus the dag's place and the context's offset, turned by the context's
   worldToClipX, worldToClipY and the column the camera looks along. What the source has to keep for the same code: the first output of
   each axis as y and z through t, then x; the brackets round single values and products (each one moves where the sprite is loaded and
   esi is restored; the third axis has fewer of them); the moved center built a term at a time, with f for the operand the DLL loads
   first in four products. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
}

extern "C" void s3dSetDMSkinSpriteDAGObjectToEyeTransform(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_RENDERCONTEXT* context, float* matrix)
{
    float x, y, z, t, f;

    x = (dag->objectToWorld[0][0]);
    y = (dag->objectToWorld[0][1]);
    z = (dag->objectToWorld[0][2]);
    t = ((y * context->worldToClipX[1]) + (z * context->worldToClipX[2]));
    matrix[0] = t + (x * context->worldToClipX[0]);
    matrix[1] = (x * context->worldToClipY[0]) + y * context->worldToClipY[1] + z * context->worldToClipY[2];
    matrix[2] = (x * context->worldToEye[0][2]) + y * context->worldToEye[1][2] + z * context->worldToEye[2][2];

    x = (dag->objectToWorld[1][0]);
    y = (dag->objectToWorld[1][1]);
    z = (dag->objectToWorld[1][2]);
    t = ((y * context->worldToClipX[1]) + (z * context->worldToClipX[2]));
    matrix[3] = t + (x * context->worldToClipX[0]);
    matrix[4] = (x * context->worldToClipY[0]) + y * context->worldToClipY[1] + z * context->worldToClipY[2];
    matrix[5] = (x * context->worldToEye[0][2]) + y * context->worldToEye[1][2] + z * context->worldToEye[2][2];

    x = dag->objectToWorld[2][0];
    y = dag->objectToWorld[2][1];
    z = dag->objectToWorld[2][2];
    t = (y * context->worldToClipX[1] + z * context->worldToClipX[2]);
    matrix[6] = t + x * context->worldToClipX[0];
    matrix[7] = (x * context->worldToClipY[0]) + y * context->worldToClipY[1] + z * context->worldToClipY[2];
    matrix[8] = (x * context->worldToEye[0][2]) + y * context->worldToEye[1][2] + z * context->worldToEye[2][2];

    f = dag->objectToWorld[2][0];
    x = f * sprite->centerOffset.z;
    f = sprite->centerOffset.y;
    x += f * dag->objectToWorld[1][0];
    x += sprite->centerOffset.x * dag->objectToWorld[0][0];
    x += dag->position.x;
    x += context->minusCameraX;

    y = dag->objectToWorld[1][1] * sprite->centerOffset.y;
    y += dag->objectToWorld[2][1] * sprite->centerOffset.z;
    f = dag->objectToWorld[0][1];
    y += f * sprite->centerOffset.x;
    y += dag->position.y;
    y += context->minusCameraY;

    z = sprite->centerOffset.x * dag->objectToWorld[0][2];
    z += dag->objectToWorld[1][2] * sprite->centerOffset.y;
    f = sprite->centerOffset.z;
    z += f * dag->objectToWorld[2][2];
    z += dag->position.z;
    z += context->minusCameraZ;

    t = ((y * context->worldToClipX[1]) + (z * context->worldToClipX[2]));
    matrix[9] = t + (x * context->worldToClipX[0]);
    matrix[10] = (x * context->worldToClipY[0]) + y * context->worldToClipY[1] + z * context->worldToClipY[2];
    matrix[11] = (x * context->worldToEye[0][2]) + y * context->worldToEye[1][2] + z * context->worldToEye[2][2];
}
