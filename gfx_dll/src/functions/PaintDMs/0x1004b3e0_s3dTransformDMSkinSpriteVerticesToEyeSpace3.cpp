/* 0x1004b3e0 s3dTransformDMSkinSpriteVerticesToEyeSpace3 (named as in the PPC client, transformSpriteVertices_1004b3e0 here before):
   turns the points of a DM sprite hung on the parts of a hierarchical sprite into the camera's directions, into the render context's
   points: for each run of points the matrix of its part (s3dSetDMSkinSpriteDAGObjectToEyeTransform 0x1004bd50), then the points in
   use. For definitions made by s3dDefineDMSprite2. The actor is not used. The same as s3dTransformDMSkinSpriteToWorldSpace2 0x1004b5f0
   but for the matrix. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "Matrixasm.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Zoneapi.h"
}

extern "C" {
void s3dSetDMSkinSpriteDAGObjectToEyeTransform(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_RENDERCONTEXT* context, float* matrix);  /* 0x1004bd50 */
}

extern "C" void s3dTransformDMSkinSpriteVerticesToEyeSpace3(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* hsprite,
                                                 T3D_RENDERCONTEXT* context)
{
    float m[4][3];
    S3D_DMSPRITEDEFINITION* definition;
    S3D_PVERTEX2* point;
    S3D_PVERTEX2* end;
    T3D_XYZ* out;
    unsigned char* used;
    DMSkinRun* run;
    unsigned int n;
    S3D_PVERTEX2* from;
    T3D_XYZ* to;
    float* matrix;
    unsigned char* inUse;
    unsigned int count;

    definition = sprite->definition;
    point = definition->data2->vertices;
    end = point + definition->data2->numVertices;
    out = context->points;
    run = definition->data2->skinRuns;
    used = definition->data2->vertexUsed;
    for (; point < end; run++) {
        s3dSetDMSkinSpriteDAGObjectToEyeTransform(sprite, &hsprite->dags[run->dag], context, m[0]);
        n = run->count;
        inUse = used;
        to = out;
        from = point;
        matrix = m[0];
        count = n;
        for (; count; from++, to++, inUse++, count--) {
            if (*inUse) {
                TRANSFORM_POINT_ASM(from, matrix, to)
            }
        }
        used += n;
        point += n;
        out += n;
    }
}
