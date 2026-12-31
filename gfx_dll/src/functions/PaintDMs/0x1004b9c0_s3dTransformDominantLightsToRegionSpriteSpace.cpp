/* 0x1004b9c0 s3dTransformDominantLightsToRegionSpriteSpace (named as in the PPC client, processPhysicsEffects_1004b9c0 here before):
   puts the lights kept for this frame (pvoidDominantLightSources 0x103a3e20, unNumDominantLightSources 0x103cb820 of them) into
   lights, one record each, as s3dLightWorldDMSpriteDef2 0x1004cca0 / s3dLightWorldDMSprite2 0x1004c740 use them: a point light (0x1e) gets its color
   times its radius squared times 0.05 and its place less center, a directional light (0x1f) its color and its direction.
   s3dTransformDominantLightsToObjectSpriteSpace 0x1004bb40 is the same for a sprite that an actor or a dag turns, s3dTransformDominantLightsToDAGSpace
   0x1004b750 for one whose points hang on several dags. The DLL's own mistake: a light with one frame and no colors keeps
   its intensity itself (t3dDefineLight 0x10019670), but it is read here as the list with one for each frame:
   the intensity's own bits are taken for an address (0x3f800000 for 1.0), and reading there as a rule ends the game. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Lightapi.h"
#include "RenderFunctions.h"
}

extern "C" {
extern unsigned int unNumDominantLightSources;               /* 0x103cb820: how many lights are kept */
extern WorldLight* pvoidDominantLightSources[];              /* 0x103a3e20: the lights */
}

extern "C" void s3dTransformDominantLightsToRegionSpriteSpace(T3D_XYZ* center, S3D_OBJECTSPACELIGHT* lights)
{
    WorldLight** light;
    WorldLight** lightsEnd;
    S3D_OBJECTSPACELIGHT* out;
    T3D_LIGHTINSTANCE* inst;
    T3D_POINTLIGHT* pl;
    DirectionalLight* dl;
    float factor;

    lightsEnd = pvoidDominantLightSources + unNumDominantLightSources;   /* 0x103a3e20, 0x103cb820 */
    out = lights;
    for (light = pvoidDominantLightSources; light < lightsEnd; light++, out++) {   /* 0x103a3e20 */
        if ((*light)->type == 0x1e) {
            out->type = (*light)->type;
            pl = (T3D_POINTLIGHT*)*light;
            inst = pl->light;
            if (inst->definition->colors) {
                out->color.x = inst->definition->colors[inst->currentFrame].red;
                out->color.y = inst->definition->colors[inst->currentFrame].green;
                out->color.z = inst->definition->colors[inst->currentFrame].blue;
            } else {
                out->color.x = inst->definition->intensity.list[inst->currentFrame];
                out->color.y = inst->definition->intensity.list[inst->currentFrame];
                out->color.z = inst->definition->intensity.list[inst->currentFrame];
            }
            factor = pl->radiusOfInfluence * pl->radiusOfInfluence * 0.05f;
            out->color.x *= factor;
            out->color.y *= factor;
            out->color.z *= factor;
            out->position.x = pl->position.x - center->x;
            out->position.y = pl->position.y - center->y;
            out->position.z = pl->position.z - center->z;
        } else if ((*light)->type == 0x1f) {
            out->type = (*light)->type;
            dl = (DirectionalLight*)*light;
            inst = dl->light;
            if (inst->definition->colors) {
                out->color.x = inst->definition->colors[inst->currentFrame].red;
                out->color.y = inst->definition->colors[inst->currentFrame].green;
                out->color.z = inst->definition->colors[inst->currentFrame].blue;
            } else {
                out->color.x = inst->definition->intensity.list[inst->currentFrame];
                out->color.y = inst->definition->intensity.list[inst->currentFrame];
                out->color.z = inst->definition->intensity.list[inst->currentFrame];
            }
            out->position.x = dl->normal.x;
            out->position.y = dl->normal.y;
            out->position.z = dl->normal.z;
        }
    }
}
