/* 0x10052320 s3dPaintDMSprite2b (named as in the Mac and PPC clients, renderDynamicMeshSprite_10052320 here before): draws an actor whose
   sprite is a DM sprite made by s3dDefineDMSprite2; _t3dRenderArrays 0x1007dea0 calls it in place of s3dPaintDMSprite2 0x100489f0 when
   g_bUseTnL 0x100f9238 is 1. Once a frame: tests the actor's sphere against the view, finds the faces seen from the camera, lights the
   points, turns those in view into the world (into s_aTempVerts 0x103a3f20, the first 5000 at most, which stands in for the definition's
   points while the faces are deferred) and defers the faces material group by material group. The actor's DM RGB track is set on the sprite
   while it is drawn. Gives 1 (also when nothing is drawn: this frame has drawn it already, or it is out of view), 0 for a definition not
   made by s3dDefineDMSprite2.
   Mistakes of the DLL's own: a face with a point past the 5000th takes what lies behind s_aTempVerts. alpha is not set again for each
   group: a transparent one whose render method has none of the three (0x40000, 0x80000, 0xC0000) takes the one of the group before, 0x10
   more when it is added to the picture. And for a definition with colors of its own (flag 0x200000) and a sprite without a DM RGB track
   `ambient` stays 0, but s3dLightObjectDMSprite2 0x1004da40 uses it: the context's ambient light is missing. */
/* The forms that decide the order of the instructions, the registers and the stack slots:
   - The point loops use the function's own x, y, z (as center does), not block-local ones: the three sums are formed once.
   - axes is read right after center's sums and handed to s3dLightObjectDMSprite2: the order of that call's loads.
   - The order of the static loop's three adds: the sprite's x goes through pos, and the right sides of eye's y and z are in
     brackets (operand keys: brackets after the first read of the sprite's position move only the
     points' side).
   - saved is set again in the animated branch: the compiler makes that the DLL's copy of its slot onto itself, and with it
     come the DLL's stack slots.
   - groupEnd = 0; is never used and leaves no instruction, but numbers groupEnd ahead of group. That puts group's reload
     before count's at the end of the static loop's branch; the other way round the compiler merges it with the reload on
     the skipped path into the loop's end. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Geom.h"
#include "Materapi.h"
#include "Ssprite.h"
#include "RenderFunctions.h"
}


extern "C" {
extern S3D_PVERTEX2 s_aTempVerts[5000];                                                         /* 0x103a3f20 */
int _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius);               /* 0x10043480 */
int _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);   /* 0x10047820 */
int s3dSetDMSpriteDMRGBTrack(T3D_WORLD* world, S3D_DMSPRITEINSTANCE* sprite, DMRGBTrack* track);   /* 0x10014b20 */
int s3dReallocateDMSpriteRenderContextPools(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050c80 */
void s3dUpdateDMSpriteTiming(S3D_DMSPRITEINSTANCE* sprite, unsigned int now);                   /* 0x100155f0 */
int s3dBackFaceCullDMSpriteInObjectSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x100490a0 */
int s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x100495c0 */
int s3dBackFaceCullDMSpriteInObjectSpaceWithTrack2(S3D_DMSPRITEINSTANCE* sprite, T3D_XYZ* eye, T3D_RENDERCONTEXT* context);   /* 0x100498d0 */
void s3dUpdateRegionLightSourceAnimations(T3D_RENDERCONTEXT* context);                          /* 0x1004e9c0 */
void s3dPickDominantLightSources(T3D_RENDERCONTEXT* context, T3D_XYZ* center, unsigned int flags, unsigned int max);   /* 0x10050b50 */
float s3dGetActorScaledAmbient(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor);   /* 0x1004ac80 */
void s3dLightObjectDMSprite2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world, float scale,
        float (*worldToSprite)[3], float (*axes)[3], float ambientScale);                       /* 0x1004da40 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
void _t3dDeferPolys(int kind, T3D_RENDERCONTEXT* context, T3D_tagBMINFO* texture, S3D_DMSPRITEDEFINITION* sprite, int first, int count,
        int bNoOffset, int bAdditive, int alpha, unsigned int flags, D3DCOLOR color, T3D_XYZ* corners);   /* 0x1006c7f0 */
}

extern "C" int s3dPaintDMSprite2b(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number)   /* number: the place in actorInstanceList */
{
    T3D_ACTORINSTANCE* actor = (T3D_ACTORINSTANCE*)world->actorInstanceList[*number];
    int bRGBTrack = 0;
    float ambient = 0;
    S3D_DMSPRITEDEFINITION* definition;
    S3D_DMSPRITEINSTANCE* sprite;
    DMSpriteData2* data;
    S3D_PVERTEX2* points;
    S3D_PVERTEX2* saved;
    MaterialDefinition** materials;
    DMMaterialRun* group;
    DMMaterialRun* groupEnd;
    T3D_XYZ eye;
    T3D_XYZ* pos;
    T3D_XYZ center;
    T3DPlacement worldToSprite;
    unsigned int count, i, first;
    int alpha;
    int result;
    float x, y, z;
    float (*axes)[3];

    if (actor->lastRenderNumber == _t3dgGlobals.device.renderNumber)
        return 1;
    actor->lastRenderNumber = _t3dgGlobals.device.renderNumber;
    sprite = (S3D_DMSPRITEINSTANCE*)context->sprite;
    definition = sprite->definition;
    if (!definition->data2)
        return 0;
    result = _t3dClipWorldSpaceSpherical(&context->frustum, &actor->location.position, actor->boundingRadius * actor->scaleFactor);
    if (result == -1)
        return 1;
    context->clipFlags = result;
    if (actor->flags & 0x20000000)       /* its matrices are to be made again */
        _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);
    x = sprite->centerOffset.x;
    y = sprite->centerOffset.y;
    z = sprite->centerOffset.z;
    center.x = (((x * actor->objectToWorld[0][0]) + (y * actor->objectToWorld[1][0])) + (z * actor->objectToWorld[2][0])) + actor->location.position.x;
    center.y = (((z * actor->objectToWorld[2][1]) + (x * actor->objectToWorld[0][1])) + (y * actor->objectToWorld[1][1])) + actor->location.position.y;
    center.z = (((x * actor->objectToWorld[0][2]) + (y * actor->objectToWorld[1][2])) + (z * actor->objectToWorld[2][2])) + actor->location.position.z;
    axes = actor->axes;
    worldToSprite.axes[0][0] = actor->worldToObject[0][0];
    worldToSprite.axes[0][1] = actor->worldToObject[0][1];
    worldToSprite.axes[0][2] = actor->worldToObject[0][2];
    worldToSprite.axes[1][0] = actor->worldToObject[1][0];
    worldToSprite.axes[1][1] = actor->worldToObject[1][1];
    worldToSprite.axes[1][2] = actor->worldToObject[1][2];
    worldToSprite.axes[2][0] = actor->worldToObject[2][0];
    worldToSprite.axes[2][1] = actor->worldToObject[2][1];
    worldToSprite.axes[2][2] = actor->worldToObject[2][2];
    x = -actor->location.position.x;
    y = -actor->location.position.y;
    z = -actor->location.position.z;
    worldToSprite.position.x = worldToSprite.axes[0][0] * x + worldToSprite.axes[1][0] * y + worldToSprite.axes[2][0] * z - sprite->centerOffset.x;
    worldToSprite.position.y = worldToSprite.axes[0][1] * x + worldToSprite.axes[1][1] * y + worldToSprite.axes[2][1] * z - sprite->centerOffset.y;
    worldToSprite.position.z = worldToSprite.axes[0][2] * x + worldToSprite.axes[1][2] * y + worldToSprite.axes[2][2] * z - sprite->centerOffset.z;
    if (actor->dmrgbTrack) {
        s3dSetDMSpriteDMRGBTrack(world, sprite, (DMRGBTrack*)actor->dmrgbTrack);
        bRGBTrack = 1;
    }
    s3dReallocateDMSpriteRenderContextPools(context, definition);
    s3dUpdateDMSpriteTiming(sprite, context->time);
    x = -context->minusCameraX;
    y = -context->minusCameraY;
    z = -context->minusCameraZ;
    eye.x = worldToSprite.axes[0][0] * x + worldToSprite.axes[1][0] * y + worldToSprite.axes[2][0] * z + worldToSprite.position.x;
    eye.y = (worldToSprite.axes[0][1] * x + worldToSprite.axes[1][1] * y + worldToSprite.axes[2][1] * z + worldToSprite.position.y);
    eye.z = (worldToSprite.axes[0][2] * x + worldToSprite.axes[1][2] * y + worldToSprite.axes[2][2] * z + worldToSprite.position.z);
    if (!sprite->dmTrack && definition->data2->planes)
        s3dBackFaceCullDMSpriteInObjectSpace2(sprite, &eye, context);
    else if (!sprite->dmTrack)
        s3dBackFaceCullDMSpriteInObjectSpaceDynamicPlanes2(sprite, &eye, context);
    else
        s3dBackFaceCullDMSpriteInObjectSpaceWithTrack2(sprite, &eye, context);
    s3dUpdateRegionLightSourceAnimations(context);
    if (!actor->dmrgbTrack)
        s3dPickDominantLightSources(context, &center, 0x30000000, 3);
    else
        s3dPickDominantLightSources(context, &center, 0x20000000, 3);
    if ((!definition->data2->numRGBColors || !(definition->flags & 0x200000))
        && (!sprite->dmRGBTrack || !(sprite->dmRGBTrack->definition->flags & 0x800000)))
        ambient = s3dGetActorScaledAmbient(world, context, actor);
    if (sprite->definition->data2->numVertexNormals)
        s3dLightObjectDMSprite2(sprite, context, world, actor->scaleFactor, worldToSprite.axes, axes, ambient);
    s3dCulledColorConvert(context->colors, definition->data2->numVertices, context->pointsInView);
    s3dUpdateMaterialPaletteAnimations(sprite->materialPalette, context);

    data = sprite->definition->data2;
    count = data->numVertices;
    groupEnd = 0;
    group = definition->data2->faceMaterialGroups;
    groupEnd = group + definition->data2->numFaceMaterialGroups;
    materials = sprite->materialPalette->entries;
    points = data->vertices;
    saved = definition->data2->vertices;
    if (count > 5000)
        count = 5000;
    pos = &sprite->centerOffset;
    if (!sprite->dmTrack) {
        for (i = 0; i < count; i++) {
            if (context->pointsInView[i]) {
                s_aTempVerts[i] = points[i];   /* 0x103a3f20 */
                x = pos->x + points[i].position.x;
                y = points[i].position.y + sprite->centerOffset.y;
                z = points[i].position.z + sprite->centerOffset.z;
                s_aTempVerts[i].position.x = (((x * actor->objectToWorld[0][0]) + (y * actor->objectToWorld[1][0])) + (z * actor->objectToWorld[2][0]))
                    + actor->location.position.x;   /* 0x103a3f20 */
                s_aTempVerts[i].position.y = (((z * actor->objectToWorld[2][1]) + (x * actor->objectToWorld[0][1])) + (y * actor->objectToWorld[1][1]))
                    + actor->location.position.y;   /* 0x103a3f20 */
                s_aTempVerts[i].position.z = (((x * actor->objectToWorld[0][2]) + (y * actor->objectToWorld[1][2])) + (z * actor->objectToWorld[2][2]))
                    + actor->location.position.z;   /* 0x103a3f20 */
            }
        }
    } else {
        float scale = _t3dgGlobals.pointScale[definition->data2->scale];
        DMTrackData2* track = sprite->dmTrack->definition->data2;
        short* frame = track->frames + sprite->dmTrack->timing.currentFrame * track->numDeformationsPerFrame * 3;
        saved = definition->data2->vertices;

        for (i = 0; i < count; i++) {
            if (context->pointsInView[i]) {
                s_aTempVerts[i] = points[i];   /* 0x103a3f20 */
                x = frame[i * 3] * scale + sprite->centerOffset.x;
                y = frame[i * 3 + 1] * scale + sprite->centerOffset.y;
                z = frame[i * 3 + 2] * scale + sprite->centerOffset.z;
                s_aTempVerts[i].position.x = (((x * actor->objectToWorld[0][0]) + (y * actor->objectToWorld[1][0])) + (z * actor->objectToWorld[2][0]))
                    + actor->location.position.x;   /* 0x103a3f20 */
                s_aTempVerts[i].position.y = (((z * actor->objectToWorld[2][1]) + (x * actor->objectToWorld[0][1])) + (y * actor->objectToWorld[1][1]))
                    + actor->location.position.y;   /* 0x103a3f20 */
                s_aTempVerts[i].position.z = (((x * actor->objectToWorld[0][2]) + (y * actor->objectToWorld[1][2])) + (z * actor->objectToWorld[2][2]))
                    + actor->location.position.z;   /* 0x103a3f20 */
            }
        }
    }

    alpha = 0xFF;
    first = 0;
    definition->data2->vertices = s_aTempVerts;   /* 0x103a3f20 */
    while (group < groupEnd) {
        MaterialDefinition* material = materials[group->material];
        unsigned int method = material->renderMethod;
        unsigned int faces = group->count;
        int bTransparent, bAlphaTest, bAdditive;
        T3D_tagBMINFO* texture;

        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        if (!method) {
            first += faces;
            group++;
            continue;
        }
        bTransparent = method & 0x1000000;
        bAlphaTest = method & 0x80;
        bAdditive = (method >> 20) & 1;
        if (material->simpleSprite)
            texture = *((SimpleSprite*)material->simpleSprite)->currentBMInfo;
        else
            texture = NULL;
        if (bAlphaTest)
            _t3dDeferPolys(1, context, texture, definition, first, faces, 1, bAdditive, 0xFF000000, 0, 0, NULL);
        else if (bTransparent) {
            if ((method & 0x10C0000) == 0x10C0000)
                alpha = 0xC0;
            else if ((method & 0x1080000) == 0x1080000)
                alpha = 0x80;
            else if ((method & 0x1040000) == 0x1040000)
                alpha = 0x40;
            if (bAdditive)
                alpha += 0x10;
            _t3dDeferPolys(2, context, texture, definition, first, faces, 1, bAdditive, alpha, 0, 0, NULL);
        } else
            _t3dDeferPolys(0, context, texture, definition, first, faces, 1, 0, 0xFF000000, 0, 0, NULL);
        first += faces;
        group++;
    }
    definition->data2->vertices = saved;
    if (bRGBTrack == 1)
        s3dSetDMSpriteDMRGBTrack(world, sprite, NULL);
    context->clipFlags = context->regionClipFlags;
    return 1;
}
