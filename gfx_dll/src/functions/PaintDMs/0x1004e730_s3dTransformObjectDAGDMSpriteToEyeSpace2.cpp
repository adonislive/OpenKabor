/* 0x1004e730 s3dTransformObjectDAGDMSpriteToEyeSpace2 (named as in the Mac and PPC clients, transformSpriteVertices here before):
   turns the points of a DM sprite whose definition was made by s3dDefineDMSprite2, hung on a part of a hierarchical sprite at a place,
   into the camera's directions: makes the matrix from the part's axes and the camera's (worldToClipX, worldToClipY, worldToEye's
   column 2); its last row is the place less the camera's (plus minusCameraX, Y and Z), turned the same way. Then it turns each point the
   render context marks in view into the context's points. s3dTransformObjectDAGDMSpriteToEyeSpace 0x1004e540 does it for definitions made by
   s3dDefineDMSprite. The DLL's own mistake: unlike s3dTransformObjectDMSpriteToEyeSpace2 0x1004e200 it does not look at the sprite's DM
   track, so a sprite with one is drawn with its definition's points.
   What the source has to keep for the same code:
   - axes, a pointer to the part's axes, and the (float) on every product, as in s3dTransformObjectDAGDMSpriteToEyeSpace; and brackets round each of
     the nine sums of the first three rows: they put the terms of every sum in the DLL's order.
   - No brackets round the sums of the last row: they would only move the place where the scheduler cuts the block (81 steps).
   - The lines in front of the loop in this order, which gives the DLL's registers. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "Matrixasm.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
}

extern "C" void s3dTransformObjectDAGDMSpriteToEyeSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_XYZ* position,
                                        T3D_RENDERCONTEXT* context)
{
    float m[4][3];
    float vx, vy, vz;
    float* matrix;
    unsigned char* inView;
    DMSpriteData2* data;
    S3D_PVERTEX2* point;
    T3D_XYZ* out;
    float (*axes)[3];
    unsigned int n;

    axes = dag->objectToWorld;

    m[0][0] = ((float)(axes[0][0] * context->worldToClipX[0]) + (float)(axes[0][1] * context->worldToClipX[1])
        + (float)(axes[0][2] * context->worldToClipX[2]));
    m[0][1] = ((float)(axes[0][0] * context->worldToClipY[0]) + (float)(axes[0][1] * context->worldToClipY[1])
        + (float)(axes[0][2] * context->worldToClipY[2]));
    m[0][2] = ((float)(axes[0][0] * context->worldToEye[0][2]) + (float)(axes[0][1] * context->worldToEye[1][2])
        + (float)(axes[0][2] * context->worldToEye[2][2]));
    m[1][0] = ((float)(axes[1][0] * context->worldToClipX[0]) + (float)(axes[1][1] * context->worldToClipX[1])
        + (float)(axes[1][2] * context->worldToClipX[2]));
    m[1][1] = ((float)(axes[1][0] * context->worldToClipY[0]) + (float)(axes[1][1] * context->worldToClipY[1])
        + (float)(axes[1][2] * context->worldToClipY[2]));
    m[1][2] = ((float)(axes[1][0] * context->worldToEye[0][2]) + (float)(axes[1][1] * context->worldToEye[1][2])
        + (float)(axes[1][2] * context->worldToEye[2][2]));
    m[2][0] = ((float)(axes[2][0] * context->worldToClipX[0]) + (float)(axes[2][1] * context->worldToClipX[1])
        + (float)(axes[2][2] * context->worldToClipX[2]));
    m[2][1] = ((float)(axes[2][0] * context->worldToClipY[0]) + (float)(axes[2][1] * context->worldToClipY[1])
        + (float)(axes[2][2] * context->worldToClipY[2]));
    m[2][2] = ((float)(axes[2][0] * context->worldToEye[0][2]) + (float)(axes[2][1] * context->worldToEye[1][2])
        + (float)(axes[2][2] * context->worldToEye[2][2]));
    vx = context->minusCameraX + position->x;
    vy = context->minusCameraY + position->y;
    vz = context->minusCameraZ + position->z;
    m[3][0] = (float)(vx * context->worldToClipX[0]) + (float)(vy * context->worldToClipX[1]) + (float)(vz * context->worldToClipX[2]);
    m[3][1] = (float)(vx * context->worldToClipY[0]) + (float)(vy * context->worldToClipY[1]) + (float)(vz * context->worldToClipY[2]);
    m[3][2] = (float)(vx * context->worldToEye[0][2]) + (float)(vy * context->worldToEye[1][2]) + (float)(vz * context->worldToEye[2][2]);
    inView = context->pointsInView;
    data = sprite->definition->data2;
    n = data->numVertices;
    matrix = m[0];
    out = context->points;
    point = data->vertices;
    for (; n; point++, out++, inView++, n--) {
        if (*inView) {
            TRANSFORM_POINT_ASM(point, matrix, out)
        }
    }
}
