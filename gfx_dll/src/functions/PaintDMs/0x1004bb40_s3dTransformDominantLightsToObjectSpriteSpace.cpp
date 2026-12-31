/* 0x1004bb40 s3dTransformDominantLightsToObjectSpriteSpace (named as in the Mac and PPC clients, processPhysicsEffects_1004bb40 here
   before): puts the lights kept for this frame (pvoidDominantLightSources 0x103a3e20, unNumDominantLightSources 0x103cb820 of them) into
   lights, one record each, as s3dLightObjectDMSprite2 0x1004da40 uses them: a point light (0x1e) gets its color times its radius squared over
   scale squared times 0.05 and its place taken by worldToSprite (4 rows of 3: a rotation, then a place), a directional light (0x1f) its color
   and its direction turned by axes (3 x 3, the sprite's axes in the world). The sprite is not used.
   The DLL's own mistake: a light with one frame and no colors keeps its intensity itself (t3dDefineLight 0x10019670), but it is read here
   as the list with one for each frame: the intensity's own bits are taken for an address (0x3f800000 for 1.0), and reading there as a rule
   ends the game. */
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

extern "C" void s3dTransformDominantLightsToObjectSpriteSpace(S3D_DMSPRITEINSTANCE* sprite, S3D_OBJECTSPACELIGHT* lights, float scale,
                                                              float (*worldToSprite)[3], float (*axes)[3])
{
    WorldLight** light;
    WorldLight** lightsEnd;
    S3D_OBJECTSPACELIGHT* out;
    T3D_LIGHTINSTANCE* inst;
    T3D_POINTLIGHT* pl;
    DirectionalLight* dl;
    float inverseScale;
    float factor;
    float x, y, z;

    inverseScale = 1.0f / scale;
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
            factor = pl->radiusOfInfluence * pl->radiusOfInfluence * inverseScale * inverseScale * 0.05f;
            out->color.x *= factor;
            out->color.y *= factor;
            out->color.z *= factor;
            x = pl->position.x;
            y = pl->position.y;
            z = pl->position.z;
            out->position.x = x * worldToSprite[0][0] + y * worldToSprite[1][0] + z * worldToSprite[2][0] + worldToSprite[3][0];
            out->position.y = x * worldToSprite[0][1] + y * worldToSprite[1][1] + z * worldToSprite[2][1] + worldToSprite[3][1];
            out->position.z = x * worldToSprite[0][2] + y * worldToSprite[1][2] + z * worldToSprite[2][2] + worldToSprite[3][2];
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
            x = dl->normal.x;
            y = dl->normal.y;
            z = dl->normal.z;
            out->position.x = x * axes[0][0] + y * axes[0][1] + z * axes[0][2];
            out->position.y = x * axes[1][0] + y * axes[1][1] + z * axes[1][2];
            out->position.z = x * axes[2][0] + y * axes[2][1] + z * axes[2][2];
        }
    }
}
