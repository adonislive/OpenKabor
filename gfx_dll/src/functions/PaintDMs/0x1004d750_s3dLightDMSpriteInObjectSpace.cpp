/* 0x1004d750 s3dLightDMSpriteInObjectSpace (named as in the Mac and PPC clients, applyPhysicsAndLightingEffects here before): for each
   light s3dPickDominantLightSources 0x10050b50 kept in pvoidDominantLightSources 0x103a3e20, takes its color (the frame's color, or its
   intensity as gray), turns a point light's position by worldToSprite (with the translation) and scales the color by its radius
   squared over scale squared * 0.05, or turns a directional light's direction by axes, and hands it to the per-point light
   function, which adds it to the render context's colors of the points in view: s3dCulledPointLightSourceEffect for a point
   light, s3dCulledScaledDirectionalLightSourceEffect for a directional one with the sprite's colors, and
   s3dCulledDirectionalLightSourceEffect for a directional one, its color times ambientScale, when the sprite has none. For a
   definition made by s3dDefineDMSprite. The DLL's own mistake: a light with one frame and no colors keeps
   its intensity itself (t3dDefineLight 0x10019670), but it is read here as the list with one for each frame:
   the intensity's own bits are taken for an address (0x3f800000 for 1.0), and reading there as a rule ends the game. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Lightapi.h"
#include "RenderFunctions.h"
}

extern "C" {
extern unsigned int unNumDominantLightSources;               /* 0x103cb820: how many lights are kept */
extern WorldLight* pvoidDominantLightSources[];              /* 0x103a3e20: the lights */
}

extern "C" void s3dLightDMSpriteInObjectSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, float scale, float* worldToSprite,
                                               float* axes, float ambientScale)
{
    S3D_DMSPRITEDEFINITION* definition;
    unsigned char (*colors)[4];
    int useColors;
    float inverseScale;
    WorldLight** light;
    WorldLight** end;
    T3D_COLOR lightColor;
    T3D_XYZ lightPosition;                  /* for a directional light its direction */
    float factor;
    float x, y, z;
    float gray;

    inverseScale = 1.0f / scale;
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
    end = pvoidDominantLightSources + unNumDominantLightSources;   /* 0x103a3e20, 0x103cb820 */
    for (light = pvoidDominantLightSources; light < end; light++) {   /* 0x103a3e20 */
        if ((*light)->type == 0x1e) {
            T3D_POINTLIGHT* point = (T3D_POINTLIGHT*)*light;

            if (point->light->definition->colors)
                lightColor = point->light->definition->colors[point->light->currentFrame];
            else {
                gray = point->light->definition->intensity.list[point->light->currentFrame];
                lightColor.red = gray;
                lightColor.green = gray;
                lightColor.blue = gray;
            }
            x = point->position.x;
            y = point->position.y;
            z = point->position.z;
            lightPosition.x = x * worldToSprite[0] + y * worldToSprite[3] + z * worldToSprite[6] + worldToSprite[9];
            lightPosition.y = x * worldToSprite[1] + y * worldToSprite[4] + z * worldToSprite[7] + worldToSprite[10];
            lightPosition.z = x * worldToSprite[2] + y * worldToSprite[5] + z * worldToSprite[8] + worldToSprite[11];
            factor = point->radiusOfInfluence * point->radiusOfInfluence * inverseScale * inverseScale * 0.05f;
            lightColor.red *= factor;
            lightColor.green *= factor;
            lightColor.blue *= factor;
            s3dCulledPointLightSourceEffect(&lightPosition, &lightColor, definition->data->vertices,
                         definition->data->vertexNormals, context->colors, definition->data->numVertices,
                         context->pointsInView);
        } else if ((*light)->type == 0x1f) {
            DirectionalLight* directional = (DirectionalLight*)*light;

            if (directional->light->definition->colors)
                lightColor = directional->light->definition->colors[directional->light->currentFrame];
            else {
                gray = directional->light->definition->intensity.list[directional->light->currentFrame];
                lightColor.red = gray;
                lightColor.green = gray;
                lightColor.blue = gray;
            }
            x = directional->normal.x;
            y = directional->normal.y;
            z = directional->normal.z;
            lightPosition.x = x * axes[0] + y * axes[1] + z * axes[2];
            lightPosition.y = x * axes[3] + y * axes[4] + z * axes[5];
            lightPosition.z = x * axes[6] + y * axes[7] + z * axes[8];
            if (useColors == 1) {
                s3dCulledScaledDirectionalLightSourceEffect(&lightPosition, &lightColor, definition->data->vertexNormals, colors,
                             context->colors, definition->data->numVertices, context->pointsInView);
            } else {
                lightColor.red *= ambientScale;
                lightColor.green *= ambientScale;
                lightColor.blue *= ambientScale;
                s3dCulledDirectionalLightSourceEffect(&lightPosition, &lightColor, definition->data->vertexNormals,
                             context->colors, definition->data->numVertices, context->pointsInView);
            }
        }
    }
}
