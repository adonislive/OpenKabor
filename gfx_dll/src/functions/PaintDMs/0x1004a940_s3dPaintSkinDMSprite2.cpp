/* 0x1004a940 s3dPaintSkinDMSprite2 (named as in the Mac and PPC clients, renderSpriteWithoutTransformation_1004a940 here before):
   draws a DM sprite whose definition was made by s3dDefineDMSprite2 and whose points hang on the parts (dags) of an actor's hierarchical
   sprite, run by run (s3dTransformDMSkinSpriteVerticesToEyeSpace3 0x1004b3e0). Its center is put in the world through the first part
   (the DLL's own mistake: for z it takes objectToWorld[2][0] where [2][2] is right), and with bSetSpriteClipFlags a ball round it, as
   large as the hierarchical sprite's, is tested against the view; the detail is set by the distance when s3dSetDynamicLOD 0x10047c50
   has turned that on; the points are turned, the faces that are seen found and the points lit; the colors are copied and scaled by the tint of each run's
   material; then the faces go on the lists of triangles that wait. Returns 1 (also when nothing of it is in view), -1 for a
   definition not made by s3dDefineDMSprite2, -49858 (0xffff3d3e) for one without point normals.
   It matches only with the x row written as the dag's place plus the sum of the products (y and z first, then x); written as
   a plain sum ending in the place, c2 adds the place before x. The detail call matches only as two calls, not one with ?:. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Materapi.h"
#include "RenderFunctions.h"
}

extern "C" {
extern int bSetSpriteClipFlags;                                                                 /* 0x100f63ec */
extern int bDynamicLODOn;                    /* 0x103cb824: 1: the detail is set by the distance */
extern float fStartLODDistance;                                                                 /* 0x100f63e0 */
extern float fLODMetricMultiplier;                                                              /* 0x100f63e4 */
int s3dAdjustDMSpriteMeshDetail2(S3D_DMSPRITEDEFINITION* definition, float distance);           /* 0x10015b50 */
int s3dReallocateDMSpriteRenderContextPools(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050c80 */
void s3dTransformDMSkinSpriteVerticesToEyeSpace3(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* hsprite,
        T3D_RENDERCONTEXT* context);                                                            /* 0x1004b3e0 */
int s3dBackFaceCullDMSpriteInEyeSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context);   /* 0x10050060 */
int s3dSetDMSpriteClipFlagsInEyeSpace(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050770 */
void s3dUpdateRegionLightSourceAnimations(T3D_RENDERCONTEXT* context);                          /* 0x1004e9c0 */
float s3dGetActorScaledAmbient(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor);   /* 0x1004ac80 */
void s3dPickDominantLightSources(T3D_RENDERCONTEXT* context, T3D_XYZ* center, unsigned int flags, unsigned int max);   /* 0x10050b50 */
void s3dLightDMSkinSpriteInObjectSpace3(S3D_DMSPRITEINSTANCE* sprite, T3D_HIERARCHICALSPRITEINSTANCE* hsprite, T3D_ACTORINSTANCE* actor,
        T3D_RENDERCONTEXT* context, T3D_WORLD* world, float ambient);                           /* 0x1004c410 */
void s3dCulledColorConvertWithAndWithoutTint_C(T3D_RGBUNION* to, T3D_RGBUNION* color, int count, unsigned char* used, unsigned char* scale);   /* 0x1007a7e0 */
void t3dCheckRenderTables(unsigned int count);                                                  /* 0x10064be0 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
void s3dTransformDMSpriteToD3DScreenSpace2(S3D_DMSPRITEDEFINITION* definition, S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x10053560 */
int s3dProcessDMSpriteInD3DScreenSpace2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* definition,
        S3D_MATERIALPALETTE* palette);                                                          /* 0x10053fb0 */
}

extern "C" int s3dPaintSkinDMSprite2(S3D_DMSPRITEINSTANCE* sprite, T3D_WORLD* world, T3D_RENDERCONTEXT* context,
        T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* hsprite)
{
    int result = 1;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    S3D_MATERIALPALETTE* palette;
    T3D_DAG* dag;
    DMSpriteData2* data;
    DMMaterialRun* group;
    DMMaterialRun* end;
    T3D_XYZ center;
    unsigned int first;
    float x, y, z;
    float radius;
    float ambient;

    if (!definition->data2)
        return -1;
    palette = sprite->materialPalette;
    dag = hsprite->dags;
    x = sprite->centerOffset.x;
    y = sprite->centerOffset.y;
    z = sprite->centerOffset.z;
    center.x = dag->position.x + ((y * dag->objectToWorld[1][0] + z * dag->objectToWorld[2][0]) + x * dag->objectToWorld[0][0]);
    center.y = z * dag->objectToWorld[2][1] + y * dag->objectToWorld[1][1] + x * dag->objectToWorld[0][1] + dag->position.y;
    center.z = y * dag->objectToWorld[1][2] + x * dag->objectToWorld[0][2] + z * dag->objectToWorld[2][0] + dag->position.z;
    radius = hsprite->definition->boundingRadius * dag->frameTransform.scale * actor->scaleFactor;
    if (bSetSpriteClipFlags && !_t3dSetSpriteClipFlags(context, center.x, center.y, center.z, radius))   /* 0x100f63ec */
        goto done;
    if (definition->data2->meshOps) {
        if (bDynamicLODOn == 1)   /* 0x103cb824 */
            s3dAdjustDMSpriteMeshDetail2(definition, ((context->minusCameraZ + actor->location.position.z) * context->worldToEye[2][2]
                + (context->minusCameraY + actor->location.position.y) * context->worldToEye[1][2]
                + (context->minusCameraX + actor->location.position.x) * context->worldToEye[0][2] - fStartLODDistance)   /* 0x100f63e0 */
                / (context->cotangentX * actor->boundingRadius * actor->scaleFactor) * fLODMetricMultiplier);   /* 0x100f63e4 */
        else
            s3dAdjustDMSpriteMeshDetail2(definition, 0.0f);
    }
    s3dReallocateDMSpriteRenderContextPools(context, definition);
    s3dTransformDMSkinSpriteVerticesToEyeSpace3(sprite, actor, hsprite, context);
    s3dBackFaceCullDMSpriteInEyeSpace2(sprite, context);
    if (!definition->data2->numVertexNormals) {
        result = 0xffff3d3e;
        goto done;
    }
    if (bSetSpriteClipFlags && context->clipFlags) {   /* 0x100f63ec */
        if ((context->clipFlags = s3dSetDMSpriteClipFlagsInEyeSpace(context, definition)) == -1)
            goto done;
    }
    s3dUpdateRegionLightSourceAnimations(context);
    ambient = s3dGetActorScaledAmbient(world, context, actor);
    s3dPickDominantLightSources(context, &center, 0x10000000, 3);
    s3dLightDMSkinSpriteInObjectSpace3(sprite, hsprite, actor, context, world, ambient);
    data = definition->data2;
    group = data->vertexMaterialGroups;
    end = group + data->numVertexMaterialGroups;
    first = 0;
    memcpy(context->specularColors, context->colors, data->numVertices * 12);
    for (; group < end; group++) {
        s3dCulledColorConvertWithAndWithoutTint_C(context->colors + first, context->specularColors + first, group->count,
            context->pointsInView + first, (unsigned char*)&palette->tints[group->material]);
        first += group->count;
    }
    t3dCheckRenderTables(definition->data2->numFaces);
    s3dUpdateMaterialPaletteAnimations(sprite->materialPalette, context);
    if (_t3dgGlobals.device.type == T3D_DEVICE_D3D) {
        s3dTransformDMSpriteToD3DScreenSpace2(definition, sprite->materialPalette, context);
        s3dProcessDMSpriteInD3DScreenSpace2(world, context, definition, sprite->materialPalette);
    }
done:
    if (bSetSpriteClipFlags)   /* 0x100f63ec */
        context->clipFlags = context->regionClipFlags;
    return result;
}
