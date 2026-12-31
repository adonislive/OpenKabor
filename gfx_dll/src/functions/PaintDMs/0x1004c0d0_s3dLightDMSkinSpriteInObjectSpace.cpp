/* 0x1004c0d0 s3dLightDMSkinSpriteInObjectSpace (named as in the Mac and PPC clients, applyPhysicsEffectsToSprite here before): for a DM
   sprite made by s3dDefineDMSprite whose points hang on the dags of a hierarchical sprite (its definition's skinRuns: for each run of points,
   how many and the dag they follow), hands each light s3dPickDominantLightSources 0x10050b50 kept in pvoidDominantLightSources 0x103a3e20 to
   the per-point light function, run by run: a point light's color scaled by its radius squared, the dag's inverseScaleSquared and 1 / scale
   squared, * 0.05, with its position taken into the dag's space (worldToObject / worldToObjectOffset) less the sprite's center offset
   (s3dCulledPointLightSourceEffect); a directional light's color times ambientScale, with its direction turned by the dag's axes
   (s3dCulledDirectionalLightSourceEffect). The sums go to the render context's colors of the points in view. s3dLightDMSpriteInObjectSpace
   0x1004d750 does the same for a sprite that is not hung on dags.
   The DLL's own mistake: a light with one frame and no colors keeps its intensity itself (t3dDefineLight 0x10019670), but it is read here
   as the list with one for each frame: the intensity's own bits are taken for an address (0x3f800000 for 1.0), and reading there as a rule
   ends the game.
   What the source has to keep for the same code: end = NULL first (unused; it numbers end before run, the order of
   the two reloads after the light loop); `definition` read right after inverseScale, and definition->data written out at each use, as in
   s3dLightDMSpriteInObjectSpace 0x1004d750; the center as three floats, copied one by one. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Lightapi.h"
#include "Zoneapi.h"
#include "RenderFunctions.h"
}
extern "C" {
extern unsigned int unNumDominantLightSources;               /* 0x103cb820: how many lights are kept */
extern WorldLight* pvoidDominantLightSources[];              /* 0x103a3e20: the lights */
}

extern "C" void s3dLightDMSkinSpriteInObjectSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_HIERARCHICALSPRITEINSTANCE* hsprite, T3D_ACTORINSTANCE* actor,
                                            T3D_RENDERCONTEXT* context, float ambientScale)
{
    S3D_DMSPRITEDEFINITION* definition;
    DMSkinRun* run;
    T3D_XYZ* point;
    T3D_XYZ* end;
    T3D_XYZ* normals;
    T3D_RGBUNION* colors;
    unsigned char* inView;
    T3D_DAG* dag;
    unsigned int n;
    float inverseScale;
    WorldLight** light;
    WorldLight** lightsEnd;
    float cx, cy, cz;
    T3D_COLOR lightColor;
    T3D_XYZ lightPosition;                  /* for a directional light its direction */
    float factor;
    float x, y, z;
    float gray;

    end = NULL;
    inverseScale = 1.0f / actor->scaleFactor;
    definition = sprite->definition;
    lightsEnd = pvoidDominantLightSources + unNumDominantLightSources;   /* 0x103a3e20, 0x103cb820 */
    cx = sprite->centerOffset.x;
    cy = sprite->centerOffset.y;
    cz = sprite->centerOffset.z;
    run = definition->data->skinRuns;
    point = definition->data->vertices;
    end = point + definition->data->numVertices;
    normals = definition->data->vertexNormals;
    colors = context->colors;
    inView = context->pointsInView;
    for (; point < end; run++) {
        dag = &hsprite->dags[run->dag];
        n = run->count;
        for (light = pvoidDominantLightSources; light < lightsEnd; light++) {   /* 0x103a3e20 */
            if ((*light)->type == 0x1e) {
                T3D_POINTLIGHT* pl = (T3D_POINTLIGHT*)*light;
                if (pl->light->definition->colors)
                    lightColor = pl->light->definition->colors[pl->light->currentFrame];
                else {
                    gray = pl->light->definition->intensity.list[pl->light->currentFrame];
                    lightColor.red = gray;
                    lightColor.green = gray;
                    lightColor.blue = gray;
                }
                factor = inverseScale * dag->inverseScaleSquared * inverseScale * pl->radiusOfInfluence * pl->radiusOfInfluence * 0.05f;
                lightColor.red *= factor;
                lightColor.green *= factor;
                lightColor.blue *= factor;
                x = pl->position.x;
                y = pl->position.y;
                z = pl->position.z;
                lightPosition.x = x * dag->worldToObject[0][0] + y * dag->worldToObject[1][0] + z * dag->worldToObject[2][0] + dag->worldToObjectOffset.x;
                lightPosition.y = x * dag->worldToObject[0][1] + y * dag->worldToObject[1][1] + z * dag->worldToObject[2][1] + dag->worldToObjectOffset.y;
                lightPosition.z = x * dag->worldToObject[0][2] + y * dag->worldToObject[1][2] + z * dag->worldToObject[2][2] + dag->worldToObjectOffset.z;
                lightPosition.x -= cx;
                lightPosition.y -= cy;
                lightPosition.z -= cz;
                s3dCulledPointLightSourceEffect(&lightPosition, &lightColor, point, normals, colors, n, inView);
            } else if ((*light)->type == 0x1f) {
                DirectionalLight* dl = (DirectionalLight*)*light;
                if (dl->light->definition->colors)
                    lightColor = dl->light->definition->colors[dl->light->currentFrame];
                else {
                    gray = dl->light->definition->intensity.list[dl->light->currentFrame];
                    lightColor.red = gray;
                    lightColor.green = gray;
                    lightColor.blue = gray;
                }
                x = dl->normal.x;
                y = dl->normal.y;
                z = dl->normal.z;
                lightPosition.x = x * dag->axes[0][0] + y * dag->axes[0][1] + z * dag->axes[0][2];
                lightPosition.y = x * dag->axes[1][0] + y * dag->axes[1][1] + z * dag->axes[1][2];
                lightPosition.z = x * dag->axes[2][0] + y * dag->axes[2][1] + z * dag->axes[2][2];
                lightColor.red *= ambientScale;
                lightColor.green *= ambientScale;
                lightColor.blue *= ambientScale;
                s3dCulledDirectionalLightSourceEffect(&lightPosition, &lightColor, normals, colors, n, inView);
            }
        }
        point += n;
        normals += n;
        colors += n;
        inView += n;
    }
}
