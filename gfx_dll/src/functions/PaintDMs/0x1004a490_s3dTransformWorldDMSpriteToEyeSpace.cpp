/* 0x1004a490 s3dTransformWorldDMSpriteToEyeSpace (named as in the PPC client, calculateAndRenderMeshLighting here before): turns the
   points of a DM sprite whose definition was made by s3dDefineDMSprite into the camera's directions, through s3dCulledTransform4x3
   (s3dCulledTransform4x3_C or its like): the matrix is the camera's worldToClipX, worldToClipY and worldToEye's column 2 for each axis
   of the world, its last row minusCameraX, Y and Z turned the same way, as in s3dTransformWorldDMSpriteToEyeSpace2 0x1004a590 without a place.
   Returns 1. It matches only with the points taken into a local at the start (later, or passed straight, gives other registers). */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "RenderFunctions.h"
}

extern "C" int s3dTransformWorldDMSpriteToEyeSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context)
{
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    T3D_XYZ* from = definition->data->vertices;
    float m[4][3];
    float x, y, z;

    m[0][0] = context->worldToClipX[0];
    m[1][0] = context->worldToClipX[1];
    m[2][0] = context->worldToClipX[2];
    m[0][1] = context->worldToClipY[0];
    m[1][1] = context->worldToClipY[1];
    m[2][1] = context->worldToClipY[2];
    m[0][2] = context->worldToEye[0][2];
    m[1][2] = context->worldToEye[1][2];
    m[2][2] = context->worldToEye[2][2];
    x = context->minusCameraX;
    y = context->minusCameraY;
    z = context->minusCameraZ;
    m[3][0] = x * m[0][0] + y * m[1][0] + z * m[2][0];
    m[3][1] = x * m[0][1] + y * m[1][1] + z * m[2][1];
    m[3][2] = x * m[0][2] + y * m[1][2] + z * m[2][2];
    s3dCulledTransform4x3(from, context->points, m, definition->data->numVertices,
        context->pointsInView);
    return 1;
}
