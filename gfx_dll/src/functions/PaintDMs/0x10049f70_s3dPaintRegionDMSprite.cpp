/* 0x10049f70 s3dPaintRegionDMSprite (the Mac client's name): draws what is seen of a region of the zone whose contents (its renderInfo's
   sprite) is a DM sprite with a definition made by s3dDefineDMSprite. When the view's planes are in use its bounding box
   (boundingBoxMin, boundingBoxMax) is tested against them and the planes it crosses kept in the context's clipFlags. The camera's place
   as the points have it (minus minusCameraX, Y, Z) goes to cameraPosition. With point normals the points are lit and turned and the faces
   go on the lists of triangles that wait when no plane was crossed, else they are drawn at once; without them the points and
   vertexNormals go to the context's spriteVertices, spriteNormals and s3dProcessDMSprite draws it, its result returned. Returns 1,
   0 for a definition not made by s3dDefineDMSprite. Unlike s3dPaintRegionDMSprite2 0x1004a0f0 the last choice does not test
   whether the view's planes are in use. */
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
int s3dBackFaceCullDMSpriteInWorldSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context);   /* 0x10050370 */
void s3dInitDMSpriteRGBPool2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world, float ambientScale);   /* 0x1004d3b0 */
void s3dLightWorldDMSpriteInWorldSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context);   /* 0x1004d1b0 */
int s3dTransformWorldDMSpriteToEyeSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context);   /* 0x1004a490 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
void t3dCheckRenderTables(unsigned int count);                                                  /* 0x10064be0 */
void s3dTransformDMSpriteToD3DScreenSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context);   /* 0x10052b50 */
int s3dProcessDMSpriteInD3DScreenSpace(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite);   /* 0x10053b00 */
int s3dProcessDMSpriteInEyeSpace2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, S3D_DMSPRITEINSTANCE* sprite);   /* 0x1004eaf0 */
int s3dProcessDMSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context);                           /* 0x10050e20 */
}

extern "C" int s3dPaintRegionDMSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_REGION* region)
{
    int result = 1;
    S3D_DMSPRITEINSTANCE* sprite = (S3D_DMSPRITEINSTANCE*)region->renderInfo->sprite;
    S3D_DMSPRITEDEFINITION* definition = sprite->definition;
    int planes;

    if (!definition->data)
        return 0;
    if (bSetSpriteClipFlags) {   /* 0x100f63ec */
        planes = _t3dClipWorldSpaceAxial(&context->frustum, &definition->data->boundingBoxMin, &definition->data->boundingBoxMax);
        if (planes == -1)
            goto done;
        context->clipFlags = planes;
    }
    context->cameraPosition.x = -context->minusCameraX;
    context->cameraPosition.y = -context->minusCameraY;
    context->cameraPosition.z = -context->minusCameraZ;
    if (definition->data->numVertexNormals > 0) {
        s3dUpdateRegionLightSourceAnimations(context);
        s3dReallocateDMSpriteRenderContextPools(context, definition);
        s3dBackFaceCullDMSpriteInWorldSpace(sprite, context);
        s3dInitDMSpriteRGBPool2(sprite, context, world, 1.0f);
        s3dLightWorldDMSpriteInWorldSpace(sprite, context);
        s3dCulledColorConvert(context->colors, definition->data->numVertices, context->pointsInView);
        s3dTransformWorldDMSpriteToEyeSpace(sprite, context);
        s3dUpdateMaterialPaletteAnimations(sprite->materialPalette, context);
        t3dCheckRenderTables(definition->data->numFaces);
        if (!context->clipFlags) {
            if (_t3dgGlobals.device.type == T3D_DEVICE_D3D) {
                s3dTransformDMSpriteToD3DScreenSpace(sprite, context);
                s3dProcessDMSpriteInD3DScreenSpace(world, context, sprite);
            }
        } else
            s3dProcessDMSpriteInEyeSpace2(world, context, sprite);
    } else {
        context->spriteVertices = definition->data->vertices;
        context->spriteNormals = definition->data->vertexNormals;
        result = s3dProcessDMSprite(world, context);
    }
done:
    if (bSetSpriteClipFlags)   /* 0x100f63ec */
        context->clipFlags = context->regionClipFlags;
    return result;
}
