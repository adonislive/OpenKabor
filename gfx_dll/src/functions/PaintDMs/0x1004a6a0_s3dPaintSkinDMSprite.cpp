/* 0x1004a6a0 s3dPaintSkinDMSprite (named as in the Mac and PPC clients, renderSpriteWithTransformation_1004a6a0 here before): as
   s3dPaintSkinDMSprite2 0x1004a940, for a DM sprite whose definition was made by s3dDefineDMSprite: its points hang on the parts (dags) of
   an actor's hierarchical sprite, run by run (s3dTransformDMSkinSpriteVerticesToEyeSpace2 0x1004af00). Its center is put in the world
   through the first part (the DLL's own mistake, as there: for z it takes objectToWorld[2][0] where [2][2] is right), and with
   bSetSpriteClipFlags a ball round it, as large as the hierarchical sprite's, is tested against the view; the detail is set by the
   distance when s3dSetDynamicLOD 0x10047c50 has turned that on; the points are turned, the faces that are seen found and the points lit;
   the colors are scaled by the tint of each point material group's material; then the faces are drawn: with bSetSpriteClipFlags, when no
   plane of the view cuts the ball, through the lists of triangles that wait, else at once. Returns 1 (also when the ball is out of view), 0
   for a definition not made by s3dDefineDMSprite, -49858 (0xffff3d3e) for one without point normals.
   It matches only with each group's first point held in a local (an unsigned short one, or none, gives other registers). */
// COMPILE_FLAGS: /O2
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
int s3dAdjustDMSpriteMeshDetail(S3D_DMSPRITEDEFINITION* definition, float distance);            /* 0x100159b0 */
void s3dUpdateRegionLightSourceAnimations(T3D_RENDERCONTEXT* context);                          /* 0x1004e9c0 */
int s3dReallocateDMSpriteRenderContextPools(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050c80 */
float s3dGetActorScaledAmbient(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor);   /* 0x1004ac80 */
void s3dTransformDMSkinSpriteVerticesToEyeSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* hsprite,
        T3D_RENDERCONTEXT* context);                                                            /* 0x1004af00 */
int s3dBackFaceCullDMSpriteInEyeSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context);   /* 0x1004fd50 */
void s3dPickDominantLightSources(T3D_RENDERCONTEXT* context, T3D_XYZ* center, unsigned int flags, unsigned int max);   /* 0x10050b50 */
void s3dInitDMSpriteRGBPool2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world, float ambientScale);   /* 0x1004d3b0 */
void s3dLightDMSkinSpriteInObjectSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_HIERARCHICALSPRITEINSTANCE* hsprite, T3D_ACTORINSTANCE* actor,
        T3D_RENDERCONTEXT* context, float ambientScale);                                        /* 0x1004c0d0 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
void t3dCheckRenderTables(unsigned int count);                                                  /* 0x10064be0 */
void s3dTransformDMSpriteToD3DScreenSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context);   /* 0x10052b50 */
int s3dProcessDMSpriteInD3DScreenSpace(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite);   /* 0x10053b00 */
int s3dProcessDMSpriteInEyeSpace2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite);   /* 0x1004eaf0 */
}

extern "C" int s3dPaintSkinDMSprite(S3D_DMSPRITEINSTANCE* sprite, T3D_WORLD* world, T3D_RENDERCONTEXT* context,
        T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* hsprite)
{
    int result = 1;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    S3D_MATERIALPALETTE* palette;
    float* m;
    DMSpriteData* data;
    DMVertexMaterialGroup* group;
    DMVertexMaterialGroup* end;
    T3D_XYZ center;
    unsigned int first;
    float x, y, z;
    float radius;
    float ambient;

    if (!definition->data)
        return 0;
    palette = sprite->materialPalette;
    m = hsprite->dags->objectToWorld[0];
    x = sprite->centerOffset.x;
    y = sprite->centerOffset.y;
    z = sprite->centerOffset.z;
    center.x = z * m[6] + y * m[3] + x * m[0] + m[9];
    center.y = z * m[7] + y * m[4] + x * m[1] + m[10];
    center.z = z * m[6] + y * m[5] + x * m[2] + m[11];
    radius = hsprite->definition->boundingRadius * actor->scaleFactor;
    if (bSetSpriteClipFlags && !_t3dSetSpriteClipFlags(context, center.x, center.y, center.z, radius))   /* 0x100f63ec */
        goto done;
    if (definition->data->meshOps) {
        if (bDynamicLODOn == 1)   /* 0x103cb824 */
            s3dAdjustDMSpriteMeshDetail(definition, ((context->minusCameraZ + actor->location.position.z) * context->worldToEye[2][2]
                + (context->minusCameraY + actor->location.position.y) * context->worldToEye[1][2]
                + (context->minusCameraX + actor->location.position.x) * context->worldToEye[0][2] - fStartLODDistance)   /* 0x100f63e0 */
                / (context->cotangentX * actor->boundingRadius * actor->scaleFactor) * fLODMetricMultiplier);   /* 0x100f63e4 */
        else
            s3dAdjustDMSpriteMeshDetail(definition, 0.0f);
    }
    s3dUpdateRegionLightSourceAnimations(context);
    s3dReallocateDMSpriteRenderContextPools(context, definition);
    ambient = s3dGetActorScaledAmbient(world, context, actor);
    s3dTransformDMSkinSpriteVerticesToEyeSpace2(sprite, actor, hsprite, context);
    s3dBackFaceCullDMSpriteInEyeSpace(sprite, context);
    if (!definition->data->numVertexNormals) {
        result = 0xffff3d3e;
        goto done;
    }
    s3dPickDominantLightSources(context, &center, 0x10000000, 3);
    s3dInitDMSpriteRGBPool2(sprite, context, world, ambient);
    s3dLightDMSkinSpriteInObjectSpace(sprite, hsprite, actor, context, ambient);
    data = definition->data;
    group = data->vertexMaterialGroups;
    end = group + data->numVertexMaterialGroups;
    for (; group < end; group++) {
        first = group->group.first;
        s3dCulledColorConvertWithTint(context->colors + first, group->group.count, context->pointsInView + first,
            (unsigned char*)&palette->tints[group->group.material]);
    }
    s3dUpdateMaterialPaletteAnimations(sprite->materialPalette, context);
    t3dCheckRenderTables(definition->data->numFaces);
    if (bSetSpriteClipFlags && !context->clipFlags) {   /* 0x100f63ec */
        if (_t3dgGlobals.device.type == T3D_DEVICE_D3D) {
            s3dTransformDMSpriteToD3DScreenSpace(sprite, context);
            s3dProcessDMSpriteInD3DScreenSpace(world, context, sprite);
        }
    } else
        s3dProcessDMSpriteInEyeSpace2(world, context, sprite);
done:
    if (bSetSpriteClipFlags)   /* 0x100f63ec */
        context->clipFlags = context->regionClipFlags;
    return result;
}
