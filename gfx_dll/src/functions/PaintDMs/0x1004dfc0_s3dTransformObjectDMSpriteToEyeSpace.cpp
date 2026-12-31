/* 0x1004dfc0 s3dTransformObjectDMSpriteToEyeSpace (named as in the Mac and PPC clients, applyLightingTransformToMesh here before):
   turns the points of a DM sprite whose definition was made by s3dDefineDMSprite, drawn for an actor at a place, into the camera's
   directions: makes the matrix from the actor's scaled axes (objectToWorld) and the camera's (worldToClipX, worldToClipY, worldToEye's
   column 2); its last row is the place less the camera's (plus minusCameraX, Y and Z), turned the same way. s3dCulledTransform4x3 then
   turns the points the render context marks in view into the context's points. The same as s3dTransformObjectDAGDMSpriteToEyeSpace 0x1004e540 but for an
   actor's axes. What the source has to keep for the same code, as there: axes, a pointer to the actor's axes, and the
   (float) on every product; with both, the sums can stand in their plain order. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Zoneapi.h"
#include "RenderFunctions.h"
}

extern "C" void s3dTransformObjectDMSpriteToEyeSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, T3D_XYZ* position,
                                          T3D_RENDERCONTEXT* context)
{
    float m[4][3];
    float vx, vy, vz;
    DMSpriteData* data;
    float (*axes)[3];

    axes = actor->objectToWorld;

    m[0][0] = (float)(axes[0][0] * context->worldToClipX[0]) + (float)(axes[0][1] * context->worldToClipX[1]) + (float)(axes[0][2] * context->worldToClipX[2]);
    m[0][1] = (float)(axes[0][0] * context->worldToClipY[0]) + (float)(axes[0][1] * context->worldToClipY[1]) + (float)(axes[0][2] * context->worldToClipY[2]);
    m[0][2] = (float)(axes[0][0] * context->worldToEye[0][2]) + (float)(axes[0][1] * context->worldToEye[1][2])
        + (float)(axes[0][2] * context->worldToEye[2][2]);
    m[1][0] = (float)(axes[1][0] * context->worldToClipX[0]) + (float)(axes[1][1] * context->worldToClipX[1]) + (float)(axes[1][2] * context->worldToClipX[2]);
    m[1][1] = (float)(axes[1][0] * context->worldToClipY[0]) + (float)(axes[1][1] * context->worldToClipY[1]) + (float)(axes[1][2] * context->worldToClipY[2]);
    m[1][2] = (float)(axes[1][0] * context->worldToEye[0][2]) + (float)(axes[1][1] * context->worldToEye[1][2])
        + (float)(axes[1][2] * context->worldToEye[2][2]);
    m[2][0] = (float)(axes[2][0] * context->worldToClipX[0]) + (float)(axes[2][1] * context->worldToClipX[1]) + (float)(axes[2][2] * context->worldToClipX[2]);
    m[2][1] = (float)(axes[2][0] * context->worldToClipY[0]) + (float)(axes[2][1] * context->worldToClipY[1]) + (float)(axes[2][2] * context->worldToClipY[2]);
    m[2][2] = (float)(axes[2][0] * context->worldToEye[0][2]) + (float)(axes[2][1] * context->worldToEye[1][2])
        + (float)(axes[2][2] * context->worldToEye[2][2]);
    vx = context->minusCameraX + position->x;
    vy = context->minusCameraY + position->y;
    vz = context->minusCameraZ + position->z;
    m[3][0] = (float)(vx * context->worldToClipX[0]) + (float)(vy * context->worldToClipX[1]) + (float)(vz * context->worldToClipX[2]);
    m[3][1] = (float)(vx * context->worldToClipY[0]) + (float)(vy * context->worldToClipY[1]) + (float)(vz * context->worldToClipY[2]);
    m[3][2] = (float)(vx * context->worldToEye[0][2]) + (float)(vy * context->worldToEye[1][2]) + (float)(vz * context->worldToEye[2][2]);
    data = sprite->definition->data;
    s3dCulledTransform4x3(data->vertices, context->points, m, data->numVertices, context->pointsInView);
}
