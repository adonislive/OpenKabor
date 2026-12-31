/* 0x1004e200 s3dTransformObjectDMSpriteToEyeSpace2 (named as in the Mac and PPC clients, transformMeshVertices here before): turns the
   points of a DM sprite whose definition was made by s3dDefineDMSprite2, drawn for an actor at a place, into the camera's directions:
   makes the matrix from the actor's scaled axes (objectToWorld) and the camera's (worldToClipX, worldToClipY, worldToEye's column 2);
   its last row is the place less the camera's (plus minusCameraX, Y and Z), turned the same way. Then it turns each point the render
   context marks in view into the context's points. A sprite with a DM track gives the frame's packed points instead
   (transformPackedVertices 0x1004b330, with the definition's scale). s3dTransformObjectDMSpriteToEyeSpace 0x1004dfc0 does it for
   definitions made by s3dDefineDMSprite.
   What the source has to keep for the same code: the matrix and the lines in front of the loop as in
   s3dTransformObjectDAGDMSpriteToEyeSpace2 0x1004e730, and axes read ahead of definition. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "Matrixasm.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Zoneapi.h"
#include "RenderFunctions.h"
}

extern "C" void transformPackedVertices(short* from, T3D_XYZ* to, float m[4][3], int count, unsigned char* used,
                                           float scale);                                        /* 0x1004b330 */

extern "C" void s3dTransformObjectDMSpriteToEyeSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, T3D_XYZ* position,
                                      T3D_RENDERCONTEXT* context)
{
    float m[4][3];
    float vx, vy, vz;
    float scale;
    float* matrix;
    unsigned char* inView;
    S3D_DMSPRITEDEFINITION* definition;
    S3D_PVERTEX2* point;
    T3D_XYZ* out;
    DMTrack* track;
    float (*axes)[3];
    unsigned int n;

    axes = actor->objectToWorld;
    definition = sprite->definition;
    scale = _t3dgGlobals.pointScale[definition->data2->scale];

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
    if (!sprite->dmTrack) {
        inView = context->pointsInView;
        n = definition->data2->numVertices;
        matrix = m[0];
        out = context->points;
        point = definition->data2->vertices;
        for (; n; point++, out++, inView++, n--) {
            if (*inView) {
                TRANSFORM_POINT_ASM(point, matrix, out)
            }
        }
    } else {
        track = sprite->dmTrack;
        transformPackedVertices(track->definition->data2->frames + track->timing.currentFrame * track->definition->data2->numDeformationsPerFrame * 3,
            context->points, m, definition->data2->numVertices, context->pointsInView, scale);
    }
}
