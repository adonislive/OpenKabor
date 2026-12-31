/* 0x100489f0 s3dPaintDMSprite2 (the Mac client's name; _t3dRenderArrays 0x1007dea0 calls it): draws an actor whose sprite (the
   context's sprite) is a DM sprite made by s3dDefineDMSprite2, once a frame (the actor's lastRenderNumber against
   _t3dgGlobals.device.renderNumber). Tests the actor's sphere against the view; puts the sprite's center in the world
   (center); makes the actor's inverse with the sprite's center offset taken off (worldToSprite) and, when the sphere is not wholly in
   view, moves the view frustum into the sprite's space with it and tests the definition's box; takes the camera into the
   sprite's space (eye) and finds the faces seen from it (by the planes, by the points, or by the DM track's frame); turns the
   points, culls, lights and draws the faces. The actor's DM RGB track is set on the sprite while it is drawn. Gives 1 (also
   when nothing is drawn: this frame has drawn it already, or it is out of view), 0 for a definition not made by
   s3dDefineDMSprite2. The DLL's own mistake: for a definition with colors of its own (flag 0x200000) and a sprite without a DM RGB track
   `ambient` is not worked out, but s3dLightObjectDMSprite2 0x1004da40 uses it all the same: the context's ambient light is then multiplied by
   whatever lies in its place on the stack. */
/* The (float) on each product of center adds no code, but each counts as one of the compiler's internal steps. With them,
   the stretch of 82 steps that ends inside the block ends where the DLL's does. That puts the test
   of `if (planes)` between worldToSprite[3][1]'s last fmul and faddp. One to four casts leave it in worldToSprite[3][2]; nine with the
   negations split (`x = p; x = -x;`) put it one gap too early. The axes local makes the lea of actor->axes come early,
   as in the DLL. */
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
int s3dBackFaceCullDMSpriteInObjectSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x100490a0 */
int s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x100495c0 */
int s3dBackFaceCullDMSpriteInObjectSpaceWithTrack2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x100498d0 */
void s3dTransformObjectDMSpriteToEyeSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, T3D_XYZ* position,
        T3D_RENDERCONTEXT* context);                                                            /* 0x1004e200 */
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
}

extern "C" int s3dPaintDMSprite2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number)   /* number: the place in actorInstanceList */
{
    T3D_ACTORINSTANCE* actor = (T3D_ACTORINSTANCE*)world->actorInstanceList[*number];
    int bRGBTrack = 0;
    S3D_DMSPRITEINSTANCE* sprite;
    S3D_DMSPRITEDEFINITION* definition;
    int planes;
    float x, y, z;
    float worldToSprite[4][3];
    float (*axes)[3];
    T3D_XYZ eye;
    float ambient;
    T3D_XYZ center;
    Frustum frustum;

    if (actor->lastRenderNumber == _t3dgGlobals.device.renderNumber)
        return 1;
    actor->lastRenderNumber = _t3dgGlobals.device.renderNumber;
    sprite = (S3D_DMSPRITEINSTANCE*)context->sprite;
    definition = sprite->definition;
    if (!definition->data2)
        return 0;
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
        planes = _t3dClipWorldSpaceAxial(&frustum, &definition->data2->boundingBoxMin, &definition->data2->boundingBoxMax);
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
    x = -context->minusCameraX;
    y = -context->minusCameraY;
    z = -context->minusCameraZ;
    eye.x = worldToSprite[2][0] * z + worldToSprite[1][0] * y + worldToSprite[0][0] * x + worldToSprite[3][0];
    eye.y = worldToSprite[2][1] * z + worldToSprite[1][1] * y + worldToSprite[0][1] * x + worldToSprite[3][1];
    eye.z = worldToSprite[2][2] * z + worldToSprite[1][2] * y + worldToSprite[0][2] * x + worldToSprite[3][2];
    if (!sprite->dmTrack && definition->data2->planes)
        s3dBackFaceCullDMSpriteInObjectSpace2(sprite, &eye, context);
    else if (!sprite->dmTrack)
        s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes2(sprite, &eye, context);
    else
        s3dBackFaceCullDMSpriteInObjectSpaceWithTrack2(sprite, &eye, context);
    s3dTransformObjectDMSpriteToEyeSpace2(sprite, actor, &center, context);
    if (planes) {
        planes = s3dSetDMSpriteClipFlagsInEyeSpace(context, definition);
        if (planes == -1)
            goto done;
        context->clipFlags = planes;
    }
    s3dUpdateRegionLightSourceAnimations(context);
    if (!actor->dmrgbTrack)
        s3dPickDominantLightSources(context, &center, 0x30000000, 3);
    else
        s3dPickDominantLightSources(context, &center, 0x20000000, 3);
    if ((!definition->data2->numRGBColors || !(definition->flags & 0x200000))
        && (!sprite->dmRGBTrack || !(sprite->dmRGBTrack->definition->flags & 0x800000)))
        ambient = s3dGetActorScaledAmbient(world, context, actor);
    if (sprite->definition->data2->numVertexNormals)
        s3dLightObjectDMSprite2(sprite, context, world, actor->scaleFactor, worldToSprite, axes, ambient);
    s3dCulledColorConvert(context->colors, definition->data2->numVertices, context->pointsInView);
    t3dCheckRenderTables(definition->data2->numFaces);
    s3dUpdateMaterialPaletteAnimations(sprite->materialPalette, context);
    if (!context->clipFlags) {
        if (_t3dgGlobals.device.type == T3D_DEVICE_D3D) {
            s3dTransformDMSpriteToD3DScreenSpace2(definition, sprite->materialPalette, context);
            s3dProcessDMSpriteInD3DScreenSpace2(world, context, definition, sprite->materialPalette);
        }
    } else
        s3dProcessDMSpriteInEyeSpace4(world, context, definition, sprite->materialPalette);
done:
    if (bRGBTrack == 1)
        s3dSetDMSpriteDMRGBTrack(world, sprite, 0);
    context->clipFlags = context->regionClipFlags;
    return 1;
}
