/* 0x1004b750 s3dTransformDominantLightsToDAGSpace (named as in the Mac and PPC clients, processPhysicsEffects_1004b750 here before):
   puts the lights kept for this frame (pvoidDominantLightSources 0x103a3e20, unNumDominantLightSources 0x103cb820 of them) into
   lights, one record each, for one run of a sprite's points hung on dag (s3dLightDMSkinSpriteInObjectSpace3 0x1004c410): a point light
   (0x1e) gets its color times its radius squared times the dag's inverseScaleSquared times scale squared times 0.05 and its place
   taken into the dag's space less the sprite's center, a directional light (0x1f) its color times ambient and its direction turned by
   the dag's axes. The DLL's own mistake: a light with one frame and no colors keeps
   its intensity itself (t3dDefineLight 0x10019670), but it is read here as the list with one for each frame:
   the intensity's own bits are taken for an address (0x3f800000 for 1.0), and reading there as a rule ends the game. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Lightapi.h"
#include "RenderFunctions.h"
}

extern "C" {
extern unsigned int unNumDominantLightSources;               /* 0x103cb820: how many lights are kept */
extern WorldLight* pvoidDominantLightSources[];              /* 0x103a3e20: the lights */
}

extern "C" void s3dTransformDominantLightsToDAGSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, float scale, float ambient,
                                               S3D_OBJECTSPACELIGHT* lights)
{
    WorldLight** light;
    WorldLight** lightsEnd;
    S3D_OBJECTSPACELIGHT* out;
    T3D_LIGHTINSTANCE* inst;
    T3D_POINTLIGHT* pl;
    DirectionalLight* dl;
    float factor;
    float x, y, z;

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
            factor = scale * dag->inverseScaleSquared * scale * pl->radiusOfInfluence * pl->radiusOfInfluence * 0.05f;
            out->color.x *= factor;
            out->color.y *= factor;
            out->color.z *= factor;
            x = pl->position.x;
            y = pl->position.y;
            z = pl->position.z;
            out->position.x = x * dag->worldToObject[0][0] + y * dag->worldToObject[1][0] + z * dag->worldToObject[2][0] +
                                     dag->worldToObjectOffset.x - sprite->centerOffset.x;
            out->position.y = x * dag->worldToObject[0][1] + y * dag->worldToObject[1][1] + z * dag->worldToObject[2][1] +
                                     dag->worldToObjectOffset.y - sprite->centerOffset.y;
            out->position.z = x * dag->worldToObject[0][2] + y * dag->worldToObject[1][2] + z * dag->worldToObject[2][2] +
                                     dag->worldToObjectOffset.z - sprite->centerOffset.z;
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
            out->color.x *= ambient;
            out->color.y *= ambient;
            out->color.z *= ambient;
            x = dl->normal.x;
            y = dl->normal.y;
            z = dl->normal.z;
            out->position.x = x * dag->axes[0][0] + y * dag->axes[0][1] + z * dag->axes[0][2];
            out->position.y = x * dag->axes[1][0] + y * dag->axes[1][1] + z * dag->axes[1][2];
            out->position.z = x * dag->axes[2][0] + y * dag->axes[2][1] + z * dag->axes[2][2];
        }
    }
}
