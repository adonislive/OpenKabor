/* 0x1004a2b0 s3dPaintRegionDMSpriteDef2 (the Mac client's name; _t3dRenderArrays 0x1007dea0, which calls it, shows that it is
   this one): draws what is seen of a region of the zone (its renderInfo's sprite, a DM sprite definition made by
   s3dDefineDMSprite2). When the view's planes are in use its bounding box (boundingBoxMin, boundingBoxMax about the center
   offset) is tested against them first and the planes it crosses kept in the context's clipFlags; the points are turned, and
   when a plane was crossed each point in view is marked with the planes it is outside of (s3dSetDMSpriteClipFlagsInEyeSpace 0x10050770: its
   result is not used, and the test after it reads clipFlags, which that function does not set, the DLL's own mistake: a region whose points
   are all outside one plane is lit all the same, and its faces are left out one by one); the points are lit; then the faces go on the
   lists of triangles that wait when the view's planes are in use and none was crossed, else they are drawn at once. Without point normals
   nothing is drawn. Returns 1, 0 for a definition not made by s3dDefineDMSprite2.
   When the planes are not in use, `planes` is read without being set, the DLL's own mistake too. It does no harm: its place is that of the
   argument region, whose address is still there and never 0, so the points are marked. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "RenderFunctions.h"
}

extern "C" {
extern int bSetSpriteClipFlags;                                                                 /* 0x100f63ec */
int _t3dClipWorldSpaceAxial(Frustum* frustum, T3D_XYZ* least, T3D_XYZ* greatest);               /* 0x10043540 */
void s3dUpdateRegionLightSourceAnimations(T3D_RENDERCONTEXT* context);                          /* 0x1004e9c0 */
int s3dReallocateDMSpriteRenderContextPools(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050c80 */
int s3dBackFaceCullWorldDMSprite2(S3D_DMSPRITEDEFINITION* mesh, S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x10050580 */
void s3dPickDominantLightSources(T3D_RENDERCONTEXT* context, T3D_XYZ* center, unsigned int flags, unsigned int max);   /* 0x10050b50 */
int s3dTransformWorldDMSpriteToEyeSpace2(S3D_DMSPRITEDEFINITION* definition, T3D_XYZ* position, T3D_RENDERCONTEXT* context);   /* 0x1004a590 */
int s3dSetDMSpriteClipFlagsInEyeSpace(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050770 */
void s3dLightWorldDMSpriteDef2(S3D_DMSPRITEDEFINITION* mesh, T3D_RENDERCONTEXT* context, T3D_WORLD* world);   /* 0x1004cca0 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
void t3dCheckRenderTables(unsigned int count);                                                  /* 0x10064be0 */
void s3dTransformDMSpriteToD3DScreenSpace2(S3D_DMSPRITEDEFINITION* definition, S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x10053560 */
int s3dProcessDMSpriteInD3DScreenSpace2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* definition,
        S3D_MATERIALPALETTE* palette);                                                          /* 0x10053fb0 */
int s3dProcessDMSpriteInEyeSpace4(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* definition,
        S3D_MATERIALPALETTE* palette);                                                          /* 0x1004f6f0 */
}

extern "C" int s3dPaintRegionDMSpriteDef2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_REGION* region)
{
    S3D_DMSPRITEDEFINITION* definition = (S3D_DMSPRITEDEFINITION*)region->renderInfo->sprite;
    T3D_XYZ least;
    T3D_XYZ greatest;
    int planes;

    if (!definition->data2)
        return 0;
    if (bSetSpriteClipFlags) {   /* 0x100f63ec */
        least.x = definition->data2->boundingBoxMin.x + definition->data2->centerOffset.x;
        least.y = definition->data2->boundingBoxMin.y + definition->data2->centerOffset.y;
        least.z = definition->data2->boundingBoxMin.z + definition->data2->centerOffset.z;
        greatest.x = definition->data2->boundingBoxMax.x + definition->data2->centerOffset.x;
        greatest.y = definition->data2->boundingBoxMax.y + definition->data2->centerOffset.y;
        greatest.z = definition->data2->boundingBoxMax.z + definition->data2->centerOffset.z;
        planes = _t3dClipWorldSpaceAxial(&context->frustum, &least, &greatest);
        if (planes == -1)
            goto done;
        context->clipFlags = planes;
    }
    if (definition->data2->numVertexNormals > 0) {
        s3dUpdateRegionLightSourceAnimations(context);
        s3dReallocateDMSpriteRenderContextPools(context, definition);
        s3dBackFaceCullWorldDMSprite2(definition, definition->data2->materialPalette, context);
        if (definition->data2->numRGBColors)
            s3dPickDominantLightSources(context, &definition->data2->centerOffset, 0x20000000, 0x40);
        else
            s3dPickDominantLightSources(context, &definition->data2->centerOffset, 0x30000000, 0x40);
        s3dTransformWorldDMSpriteToEyeSpace2(definition, &definition->data2->centerOffset, context);
        if (planes) {
            s3dSetDMSpriteClipFlagsInEyeSpace(context, definition);
            if (context->clipFlags == -1)
                goto done;
        }
        s3dLightWorldDMSpriteDef2(definition, context, world);
        s3dCulledColorConvert(context->colors, definition->data2->numVertices, context->pointsInView);
        s3dUpdateMaterialPaletteAnimations(definition->data2->materialPalette, context);
        t3dCheckRenderTables(definition->data2->numFaces);
        if (bSetSpriteClipFlags && !context->clipFlags) {   /* 0x100f63ec */
            if (_t3dgGlobals.device.type == T3D_DEVICE_D3D) {
                s3dTransformDMSpriteToD3DScreenSpace2(definition, definition->data2->materialPalette, context);
                s3dProcessDMSpriteInD3DScreenSpace2(world, context, definition, definition->data2->materialPalette);
            }
        } else
            s3dProcessDMSpriteInEyeSpace4(world, context, definition, definition->data2->materialPalette);
    }
done:
    if (bSetSpriteClipFlags)   /* 0x100f63ec */
        context->clipFlags = context->regionClipFlags;
    return 1;
}
