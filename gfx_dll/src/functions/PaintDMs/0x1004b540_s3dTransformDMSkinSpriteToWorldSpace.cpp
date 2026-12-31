/* 0x1004b540 s3dTransformDMSkinSpriteToWorldSpace: takes the points of a DM sprite hung on the parts of a hierarchical sprite into
   the world, into the render context's points (s3dCollideRayWithHSprite 0x10006130): for each run of points, the matrix of its
   part (s3dSetDMSkinSpriteDAGObjectToWorldTransform 0x1004bf60), then the points in use through s3dCulledTransform4x3. The actor is
   not used. What the source has to keep for the same code: definition->data written out at each use, and out read right after end. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Zoneapi.h"
#include "RenderFunctions.h"
}

extern "C" {
void s3dSetDMSkinSpriteDAGObjectToWorldTransform(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_RENDERCONTEXT* context, float* matrix);   /* 0x1004bf60 */
}

extern "C" void s3dTransformDMSkinSpriteToWorldSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor,
                                                     T3D_HIERARCHICALSPRITEINSTANCE* hsprite, T3D_RENDERCONTEXT* context)
{
    float matrix[4][3];
    S3D_DMSPRITEDEFINITION* definition;
    T3D_XYZ* point;
    T3D_XYZ* end;
    T3D_XYZ* out;
    unsigned char* used;
    DMSkinRun* run;
    unsigned int n;

    definition = sprite->definition;
    point = definition->data->vertices;
    end = point + definition->data->numVertices;
    out = context->points;
    run = definition->data->skinRuns;
    used = definition->data->vertexUsed;
    for (; point < end; run++) {
        s3dSetDMSkinSpriteDAGObjectToWorldTransform(sprite, &hsprite->dags[run->dag], context, matrix[0]);
        n = run->count;
        s3dCulledTransform4x3(point, out, matrix, n, used);
        point += n;
        out += n;
        used += n;
    }
}
