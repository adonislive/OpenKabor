/* 0x100480f0 s3dPaintDAGDMSprite2 (named as in the Mac and PPC clients, renderSpriteWithoutTransformation_100480f0 here before): draws
   a DM sprite whose definition was made by s3dDefineDMSprite2, hung on a part (dag) of an actor's hierarchical sprite. Puts the
   sprite's center in the world through the dag and, when the view's planes are in use (bSetSpriteClipFlags 0x100f63ec), tests its ball
   against the view. Takes the camera into the sprite's space through the dag's inverse (worldToObject, worldToObjectOffset)
   less the sprite's center offset, finds the faces seen from it, turns the points (s3dTransformObjectDAGDMSpriteToEyeSpace2
   0x1004e730), culls them, lights them, scales the colors by the tint of each run's material, and draws the faces. Gives 1 (also when
   nothing of it is in view), 0 for a definition not made by s3dDefineDMSprite2 or one without points.
   The DLL's own mistake: the faces of a sprite with a DM track are found by the track's frame, but the points that are turned are the
   definition's, so the sprite is drawn as if it had no track. */
/* As in s3dPaintDMSprite2 0x100489f0: the (float) on each product of center adds no code but counts as one of the compiler's
   internal steps. Without the casts, the test of bSetSpriteClipFlags 0x100f63ec comes one gap early in the center's x87 code, and the loop builds
   pointsInView + first as a load and add instead of the DLL's copy of first, load and add (187 bytes). */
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
void s3dUpdateDMSpriteTiming(S3D_DMSPRITEINSTANCE* sprite, unsigned int now);                   /* 0x100155f0 */
int s3dBackFaceCullDMSpriteInObjectSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x100490a0 */
int s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x100495c0 */
int s3dBackFaceCullDMSpriteInObjectSpaceWithTrack2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x100498d0 */
void s3dTransformObjectDAGDMSpriteToEyeSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, T3D_XYZ* position, T3D_RENDERCONTEXT* context);   /* 0x1004e730 */
int s3dSetDMSpriteClipFlagsInEyeSpace(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050770 */
void s3dUpdateRegionLightSourceAnimations(T3D_RENDERCONTEXT* context);                          /* 0x1004e9c0 */
void s3dPickDominantLightSources(T3D_RENDERCONTEXT* context, T3D_XYZ* center, unsigned int flags, unsigned int max);   /* 0x10050b50 */
float s3dGetActorScaledAmbient(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor);   /* 0x1004ac80 */
void s3dLightObjectDMSprite2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world, float scale,
        float (*worldToSprite)[3], float (*axes)[3], float ambientScale);                       /* 0x1004da40 */
void t3dCheckRenderTables(unsigned int count);                                                  /* 0x10064be0 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
void s3dTransformDMSpriteToD3DScreenSpace2(S3D_DMSPRITEDEFINITION* definition, S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x10053560 */
int s3dProcessDMSpriteInD3DScreenSpace2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* definition,
        S3D_MATERIALPALETTE* palette);                                                          /* 0x10053fb0 */
int s3dProcessDMSpriteInEyeSpace4(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* definition,
        S3D_MATERIALPALETTE* palette);                                                          /* 0x1004f6f0 */
int s3dProcessDMSpriteInEyeSpace3(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* definition,
        S3D_MATERIALPALETTE* palette);                                                          /* 0x1004f0e0 */
}

extern "C" int s3dPaintDAGDMSprite2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor,
        S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag)
{
    S3D_MATERIALPALETTE* palette = sprite->materialPalette;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    DMSpriteData2* data;
    DMMaterialRun* group;
    DMMaterialRun* end;
    unsigned int first;
    int planes;
    float radius;
    float ambient;
    float x, y, z;
    T3D_XYZ eye;
    T3D_XYZ center;
    float worldToSprite[4][3];

    if (!definition->data2 || !definition->data2->numVertices)
        return 0;
    x = sprite->centerOffset.x;
    y = sprite->centerOffset.y;
    z = sprite->centerOffset.z;
    center.x = (float)(z * dag->objectToWorld[2][0]) + (float)(y * dag->objectToWorld[1][0]) + (float)(x * dag->objectToWorld[0][0]) + dag->position.x;
    center.y = (float)(z * dag->objectToWorld[2][1]) + (float)(y * dag->objectToWorld[1][1]) + (float)(x * dag->objectToWorld[0][1]) + dag->position.y;
    center.z = (float)(z * dag->objectToWorld[2][2]) + (float)(y * dag->objectToWorld[1][2]) + (float)(x * dag->objectToWorld[0][2]) + dag->position.z;
    if (bSetSpriteClipFlags) {   /* 0x100f63ec */
        radius = definition->data2->boundingRadius * actor->scaleFactor * dag->frameTransform.scale;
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
    eye.x = worldToSprite[2][0] * z + worldToSprite[1][0] * y + worldToSprite[0][0] * x + worldToSprite[3][0];
    eye.y = worldToSprite[2][1] * z + worldToSprite[1][1] * y + worldToSprite[0][1] * x + worldToSprite[3][1];
    eye.z = worldToSprite[2][2] * z + worldToSprite[1][2] * y + worldToSprite[0][2] * x + worldToSprite[3][2];
    s3dReallocateDMSpriteRenderContextPools(context, definition);
    s3dUpdateDMSpriteTiming(sprite, context->time);
    if (!sprite->dmTrack && definition->data2->planes)
        s3dBackFaceCullDMSpriteInObjectSpace2(sprite, &eye, context);
    else if (!sprite->dmTrack)
        s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes2(sprite, &eye, context);
    else
        s3dBackFaceCullDMSpriteInObjectSpaceWithTrack2(sprite, &eye, context);
    s3dTransformObjectDAGDMSpriteToEyeSpace2(sprite, dag, &center, context);
    if (planes && bSetSpriteClipFlags) {   /* 0x100f63ec */
        planes = s3dSetDMSpriteClipFlagsInEyeSpace(context, definition);
        if (planes == -1)
            goto done;
        context->clipFlags = planes;
    }
    s3dUpdateRegionLightSourceAnimations(context);
    s3dPickDominantLightSources(context, &center, 0x30000000, 3);
    ambient = s3dGetActorScaledAmbient(world, context, actor);
    if (sprite->definition->data2->numVertexNormals)
        s3dLightObjectDMSprite2(sprite, context, world, actor->scaleFactor * dag->frameTransform.scale, worldToSprite, dag->axes, ambient);
    t3dCheckRenderTables(definition->data2->numFaces);
    if (palette) {
        data = definition->data2;
        group = data->vertexMaterialGroups;
        end = group + data->numVertexMaterialGroups;
        first = 0;
        for (; group < end; group++) {
            s3dCulledColorConvertWithTint(context->colors + first, group->count, context->pointsInView + first,
                (unsigned char*)&palette->tints[group->material]);
            first += group->count;
        }
    }
    s3dUpdateMaterialPaletteAnimations(sprite->materialPalette, context);
    if (!context->clipFlags) {
        if (_t3dgGlobals.device.type == T3D_DEVICE_D3D) {
            s3dTransformDMSpriteToD3DScreenSpace2(definition, sprite->materialPalette, context);
            s3dProcessDMSpriteInD3DScreenSpace2(world, context, definition, sprite->materialPalette);
        }
    } else if (bSetSpriteClipFlags)   /* 0x100f63ec */
        s3dProcessDMSpriteInEyeSpace4(world, context, definition, sprite->materialPalette);
    else
        s3dProcessDMSpriteInEyeSpace3(world, context, definition, sprite->materialPalette);
done:
    if (bSetSpriteClipFlags)   /* 0x100f63ec */
        context->clipFlags = context->regionClipFlags;
    return 1;
}
