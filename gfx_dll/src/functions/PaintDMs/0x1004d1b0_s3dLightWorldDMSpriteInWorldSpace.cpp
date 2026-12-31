/* 0x1004d1b0 s3dLightWorldDMSpriteInWorldSpace (named as in the Mac and PPC clients, applyMeshEffects here before): as
   s3dLightDMSpriteInObjectSpace 0x1004d750, but for each of the render context's own lights that shines on what stands still (flag
   0x20000000), with its position or direction as it is: a point light's color scaled by its radius squared * 0.05 goes to
   s3dCulledPointLightSourceEffect, a directional light's to s3dCulledScaledDirectionalLightSourceEffect with the sprite's colors when
   it has them, else to s3dCulledDirectionalLightSourceEffect. They add to the context's colors of the points in view. For a definition
   made by s3dDefineDMSprite. The DLL's own mistake: a light with one frame and no colors keeps
   its intensity itself (t3dDefineLight 0x10019670), but it is read here as the list with one for each frame:
   the intensity's own bits are taken for an address (0x3f800000 for 1.0), and reading there as a rule ends the game. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Lightapi.h"
#include "RenderFunctions.h"
}

extern "C" void s3dLightWorldDMSpriteInWorldSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context)
{
    S3D_DMSPRITEDEFINITION* definition;
    unsigned char (*colors)[4];
    int useColors;
    WorldLight** light;
    WorldLight** end;
    T3D_COLOR c;
    float k;
    float gray;

    useColors = 0;
    colors = 0;
    definition = sprite->definition;
    if (definition->data->numRGBColors && (definition->flags & 0x200000)) {
        useColors = 1;
        colors = (unsigned char (*)[4])definition->data->rgbColors;
    } else if (sprite->dmRGBTrack && (sprite->dmRGBTrack->definition->flags & 0x800000)) {
        useColors = 1;
        colors = (unsigned char (*)[4])sprite->dmRGBTrack->definition->frames[sprite->dmRGBTrack->timing.currentFrame];
    }
    end = context->lights + context->lightCount;
    for (light = context->lights; light < end; light++) {
        if ((*light)->type == 0x1e) {
            T3D_POINTLIGHT* point = (T3D_POINTLIGHT*)*light;

            if (point->flags & 0x20000000) {
                if (point->light->definition->colors)
                    c = point->light->definition->colors[point->light->currentFrame];
                else {
                    gray = point->light->definition->intensity.list[point->light->currentFrame];
                    c.red = gray;
                    c.green = gray;
                    c.blue = gray;
                }
                k = point->radiusOfInfluence * point->radiusOfInfluence * 0.05f;
                c.red *= k;
                c.green *= k;
                c.blue *= k;
                s3dCulledPointLightSourceEffect(&point->position, &c, definition->data->vertices,
                             definition->data->vertexNormals, context->colors,
                             definition->data->numVertices, context->pointsInView);
            }
        } else if ((*light)->type == 0x1f) {
            DirectionalLight* directional = (DirectionalLight*)*light;

            if (directional->flags & 0x20000000) {
                if (directional->light->definition->colors)
                    c = directional->light->definition->colors[directional->light->currentFrame];
                else {
                    gray = directional->light->definition->intensity.list[directional->light->currentFrame];
                    c.red = gray;
                    c.green = gray;
                    c.blue = gray;
                }
                if (useColors == 1) {
                    s3dCulledScaledDirectionalLightSourceEffect(&directional->normal, &c,
                                 definition->data->vertexNormals, colors, context->colors,
                                 definition->data->numVertices, context->pointsInView);
                } else {
                    s3dCulledDirectionalLightSourceEffect(&directional->normal, &c,
                                 definition->data->vertexNormals, context->colors,
                                 definition->data->numVertices, context->pointsInView);
                }
            }
        }
    }
}
