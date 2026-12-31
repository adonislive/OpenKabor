/* 0x1004b5f0 s3dTransformDMSkinSpriteToWorldSpace2: takes the points of a DM sprite hung on the parts of a hierarchical sprite into the
   world, into the render context's points (s3dCollideRayWithHSprite 0x10006130): for each run of points the matrix of its part
   (s3dSetDMSkinSpriteDAGObjectToWorldTransform2 0x1004c010), then the points in use. For definitions made by s3dDefineDMSprite2;
   s3dTransformDMSkinSpriteToWorldSpace 0x1004b540 does it for the others. The actor is not used.
   The same as s3dTransformDMSkinSpriteVerticesToEyeSpace3 0x1004b3e0 but for the matrix. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
#include "Matrixasm.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Zoneapi.h"
}

extern "C" {
void s3dSetDMSkinSpriteDAGObjectToWorldTransform2(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_RENDERCONTEXT* context, float* matrix);  /* 0x1004c010 */
}

extern "C" void s3dTransformDMSkinSpriteToWorldSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* hsprite,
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
        s3dSetDMSkinSpriteDAGObjectToWorldTransform2(sprite, &hsprite->dags[run->dag], context, m[0]);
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
