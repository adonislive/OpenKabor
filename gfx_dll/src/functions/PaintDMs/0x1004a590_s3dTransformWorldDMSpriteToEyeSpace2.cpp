/* 0x1004a590 s3dTransformWorldDMSpriteToEyeSpace2 (named as in the PPC client, transformMeshCoordinates here before): turns the points
   of a DM sprite definition made by s3dDefineDMSprite2, placed at position, into the camera's directions: the matrix is the camera's
   worldToClipX, worldToClipY and worldToEye's column 2 for each axis of the world, its last row the place less the camera's
   (plus minusCameraX, Y and Z), turned the same way. Returns 1. The call hands s3dCulledPTransform4x3_C a sixth argument, the scale of the packed points
   (_t3dgGlobals.pointScale[scale]), which that function does not read. It matches only with the scale put in a local just before the
   call (passed straight from the table, it is pushed as an integer; set at the start, the code moves). */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "RenderFunctions.h"
}

extern "C" {
void s3dCulledPTransform4x3_C(S3D_PVERTEX2* from, T3D_XYZ* to, float m[4][3], int count, unsigned char* used,
        float scale);                                                                      /* 0x1004b2b0; it takes no scale: above */
}

extern "C" int s3dTransformWorldDMSpriteToEyeSpace2(S3D_DMSPRITEDEFINITION* definition, T3D_XYZ* position, T3D_RENDERCONTEXT* context)
{
    float m[4][3];
    float x, y, z;
    DMSpriteData2* data;
    float scale;

    m[0][0] = context->worldToClipX[0];
    m[1][0] = context->worldToClipX[1];
    m[2][0] = context->worldToClipX[2];
    m[0][1] = context->worldToClipY[0];
    m[1][1] = context->worldToClipY[1];
    m[2][1] = context->worldToClipY[2];
    m[0][2] = context->worldToEye[0][2];
    m[1][2] = context->worldToEye[1][2];
    m[2][2] = context->worldToEye[2][2];
    x = context->minusCameraX + position->x;
    y = context->minusCameraY + position->y;
    z = context->minusCameraZ + position->z;
    m[3][0] = x * m[0][0] + y * m[1][0] + z * m[2][0];
    m[3][1] = x * m[0][1] + y * m[1][1] + z * m[2][1];
    m[3][2] = x * m[0][2] + y * m[1][2] + z * m[2][2];
    data = definition->data2;
    scale = _t3dgGlobals.pointScale[data->scale];
    s3dCulledPTransform4x3_C(data->vertices, context->points, m, data->numVertices, context->pointsInView,
        scale);
    return 1;
}
