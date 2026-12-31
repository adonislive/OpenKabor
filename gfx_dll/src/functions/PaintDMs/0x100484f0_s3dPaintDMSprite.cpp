/* 0x100484f0 s3dPaintDMSprite (the Mac client's name; _t3dRenderArrays 0x1007dea0 calls it): as s3dPaintDMSprite2 0x100489f0,
   for an actor whose sprite (the context's sprite) is a DM sprite made by s3dDefineDMSprite. Once a frame: tests the
   actor's sphere against the view; puts the sprite's center in the world (center); makes the actor's inverse with the
   sprite's center offset taken off (worldToSprite) and, when the sphere is not wholly in view, moves the view frustum into the sprite's
   space with it and tests the definition's box. While it is drawn, the actor's DM RGB track is set on the sprite, and the
   frame now of the sprite's DM track stands in for the definition's points. Takes the camera into the sprite's space (eye),
   finds the faces seen from it, lights, turns and draws them. Gives 1 (also when nothing is drawn: this frame has drawn it
   already, it has no material groups, or it is out of view), 0 for a definition not made by s3dDefineDMSprite. */
/* As in s3dPaintDMSprite2: the (float) on each product of center adds no code. It moves the end of the block's stretch of 82
   steps so that the test of `if (planes)` sits between worldToSprite[3][1]'s last fmul and faddp, as in the DLL. Without the casts,
   only that test's place differs (31 bytes). s3dTransformObjectDMSpriteToEyeSpace gets the center, not the eye; passing the eye
   swaps the two in the frame. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Geom.h"
#include "Materapi.h"
#include "RenderFunctions.h"
}

extern "C" {
int _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius);               /* 0x10043480 */
int _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);   /* 0x10047820 */
void s3dTransformFrustumPlanesToObjectSpace(Frustum* from, float worldToSprite[4][3], float axes[3][3], Frustum* to);   /* 0x10049d80 */
int _t3dClipWorldSpaceAxial(Frustum* frustum, T3D_XYZ* least, T3D_XYZ* greatest);               /* 0x10043540 */
int s3dSetDMSpriteDMRGBTrack(T3D_WORLD* world, S3D_DMSPRITEINSTANCE* sprite, DMRGBTrack* track);   /* 0x10014b20 */
int s3dReallocateDMSpriteRenderContextPools(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050c80 */
void s3dUpdateDMSpriteTiming(S3D_DMSPRITEINSTANCE* sprite, unsigned int now);                   /* 0x100155f0 */
void s3dUpdateRegionLightSourceAnimations(T3D_RENDERCONTEXT* context);                          /* 0x1004e9c0 */
void s3dPickDominantLightSources(T3D_RENDERCONTEXT* context, T3D_XYZ* center, unsigned int flags, unsigned int max);   /* 0x10050b50 */
float s3dGetActorScaledAmbient(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor);   /* 0x1004ac80 */
int s3dBackFaceCullDMSpriteInObjectSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x10048eb0 */
int s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x10049270 */
void s3dInitDMSpriteRGBPool2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world, float ambientScale);   /* 0x1004d3b0 */
void s3dLightDMSpriteInObjectSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, float scale, float* worldToSprite,
        float* axes, float ambientScale);                                                       /* 0x1004d750 */
void s3dTransformObjectDMSpriteToEyeSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, T3D_XYZ* position,
        T3D_RENDERCONTEXT* context);                                                            /* 0x1004dfc0 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
void t3dCheckRenderTables(unsigned int count);                                                  /* 0x10064be0 */
void s3dTransformDMSpriteToD3DScreenSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context);   /* 0x10052b50 */
int s3dProcessDMSpriteInD3DScreenSpace(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite);   /* 0x10053b00 */
int s3dProcessDMSpriteInEyeSpace2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite);   /* 0x1004eaf0 */
}

extern "C" int s3dPaintDMSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number)   /* number: the place in actorInstanceList */
{
    T3D_ACTORINSTANCE* actor;
    S3D_DMSPRITEINSTANCE* sprite;
    S3D_DMSPRITEDEFINITION* definition;
    DMSpriteData* data;
    int bRGBTrack = 0;
    int bTrack = 0;
    int planes;
    float x, y, z;
    float worldToSprite[4][3];
    float (*axes)[3];
    T3D_XYZ* saved;
    T3D_XYZ center;
    T3D_XYZ eye;
    float ambient;
    Frustum frustum;

    sprite = (S3D_DMSPRITEINSTANCE*)context->sprite;
    definition = sprite->definition;
    if (!definition->data)
        return 0;
    actor = (T3D_ACTORINSTANCE*)world->actorInstanceList[*number];
    if (actor->lastRenderNumber == _t3dgGlobals.device.renderNumber)
        return 1;
    actor->lastRenderNumber = _t3dgGlobals.device.renderNumber;
    if (!definition->data->vertexMaterialGroups || !definition->data->faceMaterialGroups) {
        context->clipFlags = context->regionClipFlags;
        return 1;
    }
    planes = _t3dClipWorldSpaceSpherical(&context->frustum, &actor->location.position, actor->boundingRadius * actor->scaleFactor);
    if (planes == -1)
        return 1;
    context->clipFlags = planes;
    if (actor->flags & 0x20000000)       /* its matrices are to be made again */
        _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
    axes = actor->axes;
    x = sprite->centerOffset.x;
    y = sprite->centerOffset.y;
    z = sprite->centerOffset.z;
    center.x = (float)(z * actor->objectToWorld[2][0]) + (float)(y * actor->objectToWorld[1][0]) + (float)(x * actor->objectToWorld[0][0])
        + actor->location.position.x;
    center.y = (float)(z * actor->objectToWorld[2][1]) + (float)(y * actor->objectToWorld[1][1]) + (float)(x * actor->objectToWorld[0][1])
        + actor->location.position.y;
    center.z = (float)(z * actor->objectToWorld[2][2]) + (float)(y * actor->objectToWorld[1][2]) + (float)(x * actor->objectToWorld[0][2])
        + actor->location.position.z;
    worldToSprite[0][0] = actor->worldToObject[0][0];
    worldToSprite[0][1] = actor->worldToObject[0][1];
    worldToSprite[0][2] = actor->worldToObject[0][2];
    worldToSprite[1][0] = actor->worldToObject[1][0];
    worldToSprite[1][1] = actor->worldToObject[1][1];
    worldToSprite[1][2] = actor->worldToObject[1][2];
    worldToSprite[2][0] = actor->worldToObject[2][0];
    worldToSprite[2][1] = actor->worldToObject[2][1];
    worldToSprite[2][2] = actor->worldToObject[2][2];
    x = -actor->location.position.x;
    y = -actor->location.position.y;
    z = -actor->location.position.z;
    worldToSprite[3][0] = worldToSprite[2][0] * z + worldToSprite[1][0] * y + worldToSprite[0][0] * x - sprite->centerOffset.x;
    worldToSprite[3][1] = worldToSprite[2][1] * z + worldToSprite[1][1] * y + worldToSprite[0][1] * x - sprite->centerOffset.y;
    worldToSprite[3][2] = worldToSprite[2][2] * z + worldToSprite[1][2] * y + worldToSprite[0][2] * x - sprite->centerOffset.z;
    if (planes) {
        s3dTransformFrustumPlanesToObjectSpace(&context->frustum, worldToSprite, axes, &frustum);
        planes = _t3dClipWorldSpaceAxial(&frustum, &definition->data->boundingBoxMin, &definition->data->boundingBoxMax);
        if (planes == -1)
            return 1;
        context->clipFlags = planes;
    }
    if (actor->dmrgbTrack) {
        s3dSetDMSpriteDMRGBTrack(world, sprite, (DMRGBTrack*)actor->dmrgbTrack);
        bRGBTrack = 1;
    }
    s3dReallocateDMSpriteRenderContextPools(context, definition);
    s3dUpdateDMSpriteTiming(sprite, context->time);
    if (sprite->dmTrack) {
        data = definition->data;
        bTrack = 1;
        saved = data->vertices;
        data->vertices = sprite->dmTrack->definition->data->frames[sprite->dmTrack->timing.currentFrame];
    }
    s3dUpdateRegionLightSourceAnimations(context);
    if (!actor->dmrgbTrack)
        s3dPickDominantLightSources(context, &center, 0x30000000, 3);
    else
        s3dPickDominantLightSources(context, &center, 0x20000000, 3);
    if ((!definition->data->numRGBColors || !(definition->flags & 0x200000))
        && (!sprite->dmRGBTrack || !(sprite->dmRGBTrack->definition->flags & 0x800000)))
        ambient = s3dGetActorScaledAmbient(world, context, actor);
    x = -context->minusCameraX;
    y = -context->minusCameraY;
    z = -context->minusCameraZ;
    eye.x = worldToSprite[2][0] * z + worldToSprite[1][0] * y + worldToSprite[0][0] * x + worldToSprite[3][0];
    eye.y = worldToSprite[2][1] * z + worldToSprite[1][1] * y + worldToSprite[0][1] * x + worldToSprite[3][1];
    eye.z = worldToSprite[2][2] * z + worldToSprite[1][2] * y + worldToSprite[0][2] * x + worldToSprite[3][2];
    if (!sprite->dmTrack && definition->data->planes)
        s3dBackFaceCullDMSpriteInObjectSpace(sprite, &eye, context);
    else
        s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes(sprite, &eye, context);
    s3dInitDMSpriteRGBPool2(sprite, context, world, ambient);
    if (sprite->definition->data->vertexNormals)
        s3dLightDMSpriteInObjectSpace(sprite, context, actor->scaleFactor, worldToSprite[0], axes[0], ambient);
    s3dCulledColorConvert(context->colors, definition->data->numVertices, context->pointsInView);
    s3dTransformObjectDMSpriteToEyeSpace(sprite, actor, &center, context);
    s3dUpdateMaterialPaletteAnimations(sprite->materialPalette, context);
    t3dCheckRenderTables(definition->data->numFaces);
    if (!context->clipFlags) {
        if (_t3dgGlobals.device.type == T3D_DEVICE_D3D) {
            s3dTransformDMSpriteToD3DScreenSpace(sprite, context);
            s3dProcessDMSpriteInD3DScreenSpace(world, context, sprite);
        }
    } else
        s3dProcessDMSpriteInEyeSpace2(world, context, sprite);
    if (bRGBTrack == 1)
        s3dSetDMSpriteDMRGBTrack(world, sprite, 0);
    if (bTrack == 1)
        definition->data->vertices = saved;
    context->clipFlags = context->regionClipFlags;
    return 1;
}
