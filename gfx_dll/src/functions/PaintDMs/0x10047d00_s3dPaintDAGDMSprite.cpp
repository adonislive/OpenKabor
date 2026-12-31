/* 0x10047d00 s3dPaintDAGDMSprite (named as in the Mac and PPC clients, renderSpriteWithTransformation_10047d00 here before): as
   s3dPaintDAGDMSprite2 0x100480f0, for a DM sprite whose definition was made by s3dDefineDMSprite, hung
   on a part (dag) of an actor's hierarchical sprite. Puts the sprite's center in the world through the dag and, when the
   view's planes are in use (bSetSpriteClipFlags 0x100f63ec), tests its ball against the view. While it is drawn, the frame
   now of the sprite's DM track stands in for the definition's points. Takes the camera into the sprite's space through the
   dag's inverse less the sprite's center offset, finds the faces seen from it, lights and turns the points
   (s3dTransformObjectDAGDMSpriteToEyeSpace 0x1004e540), scales the colors by the tint of each point material group's material, and
   draws the faces. Gives 1 (also when nothing is drawn: no material groups, or the ball is out of view), 0 for a definition not made by
   s3dDefineDMSprite. */
/* As in s3dPaintDMSprite2 0x100489f0, the products of center and of eye carry a (float) that adds no code but counts as one
   of the compiler's internal steps (its stretches of 82 steps). With the center's alone, the loop builds pointsInView + first
   as a copy of first, a load and an add (the DLL: a load and an add, 2 bytes less). Writing the eye's negations as two
   statements each (x = c; x = -x;) or casting only the eye's x row also matches. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Geom.h"
#include "Hsprite.h"
#include "Materapi.h"
#include "RenderFunctions.h"
}

extern "C" {
extern int bSetSpriteClipFlags;                    /* 0x100f63ec: 1: the view's planes are in use */
int _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius);               /* 0x10043480 */
int s3dReallocateDMSpriteRenderContextPools(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050c80 */
void s3dUpdateRegionLightSourceAnimations(T3D_RENDERCONTEXT* context);                          /* 0x1004e9c0 */
void s3dPickDominantLightSources(T3D_RENDERCONTEXT* context, T3D_XYZ* center, unsigned int flags, unsigned int max);   /* 0x10050b50 */
float s3dGetActorScaledAmbient(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor);   /* 0x1004ac80 */
void s3dUpdateDMSpriteTiming(S3D_DMSPRITEINSTANCE* sprite, unsigned int now);                   /* 0x100155f0 */
int s3dBackFaceCullDMSpriteInObjectSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x10048eb0 */
int s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x10049270 */
void s3dInitDMSpriteRGBPool2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world, float ambientScale);   /* 0x1004d3b0 */
void s3dLightDMSpriteInObjectSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, float scale, float* worldToSprite,
        float* axes, float ambientScale);                                                       /* 0x1004d750 */
void s3dTransformObjectDAGDMSpriteToEyeSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_XYZ* position, T3D_RENDERCONTEXT* context);   /* 0x1004e540 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
void t3dCheckRenderTables(unsigned int count);                                                  /* 0x10064be0 */
void s3dTransformDMSpriteToD3DScreenSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context);   /* 0x10052b50 */
int s3dProcessDMSpriteInD3DScreenSpace(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite);   /* 0x10053b00 */
int s3dProcessDMSpriteInEyeSpace2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite);   /* 0x1004eaf0 */
}

extern "C" int s3dPaintDAGDMSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor,
        S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag)
{
    int bTrack = 0;
    S3D_MATERIALPALETTE* palette = sprite->materialPalette;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    DMSpriteData* data;
    DMVertexMaterialGroup* group;
    DMVertexMaterialGroup* end;
    T3D_XYZ* saved;
    unsigned int first;
    int planes;
    float radius;
    float ambient;
    float x, y, z;
    T3D_XYZ center;
    T3D_XYZ eye;
    float worldToSprite[4][3];

    if (!definition->data)
        return 0;
    if (!definition->data->vertexMaterialGroups || !definition->data->faceMaterialGroups) {
        if (bSetSpriteClipFlags)   /* 0x100f63ec */
            context->clipFlags = context->regionClipFlags;
        return 1;
    }
    x = sprite->centerOffset.x;
    y = sprite->centerOffset.y;
    z = sprite->centerOffset.z;
    center.x = (float)(z * dag->objectToWorld[2][0]) + (float)(y * dag->objectToWorld[1][0]) + (float)(x * dag->objectToWorld[0][0]) + dag->position.x;
    center.y = (float)(z * dag->objectToWorld[2][1]) + (float)(y * dag->objectToWorld[1][1]) + (float)(x * dag->objectToWorld[0][1]) + dag->position.y;
    center.z = (float)(z * dag->objectToWorld[2][2]) + (float)(y * dag->objectToWorld[1][2]) + (float)(x * dag->objectToWorld[0][2]) + dag->position.z;
    if (bSetSpriteClipFlags) {   /* 0x100f63ec */
        radius = definition->data->boundingRadius * actor->scaleFactor * dag->frameTransform.scale;
        planes = _t3dClipWorldSpaceSpherical(&context->frustum, &center, radius);
        if (planes == -1)
            return 1;
        context->clipFlags = planes;
    }
    worldToSprite[0][0] = dag->worldToObject[0][0];
    worldToSprite[0][1] = dag->worldToObject[0][1];
    worldToSprite[0][2] = dag->worldToObject[0][2];
    worldToSprite[1][0] = dag->worldToObject[1][0];
    worldToSprite[1][1] = dag->worldToObject[1][1];
    worldToSprite[1][2] = dag->worldToObject[1][2];
    worldToSprite[2][0] = dag->worldToObject[2][0];
    worldToSprite[2][1] = dag->worldToObject[2][1];
    worldToSprite[2][2] = dag->worldToObject[2][2];
    worldToSprite[3][0] = dag->worldToObjectOffset.x - sprite->centerOffset.x;
    worldToSprite[3][1] = dag->worldToObjectOffset.y - sprite->centerOffset.y;
    worldToSprite[3][2] = dag->worldToObjectOffset.z - sprite->centerOffset.z;
    x = -context->minusCameraX;
    y = -context->minusCameraY;
    z = -context->minusCameraZ;
    eye.x = (float)(worldToSprite[2][0] * z) + (float)(worldToSprite[1][0] * y) + (float)(worldToSprite[0][0] * x) + worldToSprite[3][0];
    eye.y = (float)(worldToSprite[2][1] * z) + (float)(worldToSprite[1][1] * y) + (float)(worldToSprite[0][1] * x) + worldToSprite[3][1];
    eye.z = (float)(worldToSprite[2][2] * z) + (float)(worldToSprite[1][2] * y) + (float)(worldToSprite[0][2] * x) + worldToSprite[3][2];
    s3dReallocateDMSpriteRenderContextPools(context, definition);
    s3dUpdateRegionLightSourceAnimations(context);
    s3dPickDominantLightSources(context, &center, 0x30000000, 3);
    ambient = s3dGetActorScaledAmbient(world, context, actor);
    s3dUpdateDMSpriteTiming(sprite, context->time);
    if (sprite->dmTrack) {
        data = definition->data;
        bTrack = 1;
        saved = data->vertices;
        data->vertices = sprite->dmTrack->definition->data->frames[sprite->dmTrack->timing.currentFrame];
    }
    if (!sprite->dmTrack && definition->data->planes)
        s3dBackFaceCullDMSpriteInObjectSpace(sprite, &eye, context);
    else
        s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes(sprite, &eye, context);
    s3dInitDMSpriteRGBPool2(sprite, context, world, ambient);
    if (sprite->definition->data->vertexNormals)
        s3dLightDMSpriteInObjectSpace(sprite, context, actor->scaleFactor, worldToSprite[0], dag->axes[0], ambient);
    s3dTransformObjectDAGDMSpriteToEyeSpace(sprite, dag, &center, context);
    if (palette) {
        data = definition->data;
        group = data->vertexMaterialGroups;
        end = group + data->numVertexMaterialGroups;
        for (; group < end; group++) {
            first = group->group.first;
            s3dCulledColorConvertWithTint(context->colors + first, group->group.count, context->pointsInView + first,
                (unsigned char*)&palette->tints[group->group.material]);
        }
    }
    s3dUpdateMaterialPaletteAnimations(sprite->materialPalette, context);
    t3dCheckRenderTables(definition->data->numFaces);
    if (!context->clipFlags) {
        if (_t3dgGlobals.device.type == T3D_DEVICE_D3D) {
            s3dTransformDMSpriteToD3DScreenSpace(sprite, context);
            s3dProcessDMSpriteInD3DScreenSpace(world, context, sprite);
        }
    } else
        s3dProcessDMSpriteInEyeSpace2(world, context, sprite);
    if (bTrack == 1)
        definition->data->vertices = saved;
    if (bSetSpriteClipFlags)   /* 0x100f63ec */
        context->clipFlags = context->regionClipFlags;
    return 1;
}
