// 0x1007dea0 _t3dRenderArrays: draws what the visibility library (dpvs.dll) found visible, kept in three lists by MyCommander::command
// 0x1007db00: the regions, then the actors with a DM sprite, then the other actors, the last two from the end to the start. A region's
// ambient light is moved on to its next frame, if that is due. A 3D sprite (0x0c) and the empty object (0) are in the third list too, but
// nothing here draws them. The name is as in the Mac symbols. The DLL's own mistake: for an ambient light with several frames, skipFrames
// and an update interval of 0 it divides by 0, which ends the game.
#include "T3ddev.h"
#include "T3ddevi.h"
#include "DPVS.h"
extern "C" {
#include "Lightapi.h"
}

extern "C" {
int __cdecl _t3dPaintBlitSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);                /* 0x10041780 */
int __cdecl _t3dPaintHierarchicalSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor);    /* 0x100442b0 */
int __cdecl _t3dPaint2DSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);                  /* 0x10046c00 */
int __cdecl s3dPaintDMSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);                   /* 0x100484f0 */
int __cdecl s3dPaintDMSprite2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);                  /* 0x100489f0 */
int __cdecl s3dPaintDMSprite2b(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);                 /* 0x10052320 */
int __cdecl s3dPaintRegionDMSprite2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_REGION* region);              /* 0x1004a0f0 */
int __cdecl s3dPaintRegionDMSpriteDef2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_REGION* region);           /* 0x1004a2b0 */
int __cdecl s3dPaintRegionDMSpriteDef2b(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_REGION* region);          /* 0x10051cf0 */
}

void _t3dRenderArrays(void)
{
    int i;
    int rgbModel;
    DPVSEntry* entry;
    T3D_REGION* region;
    T3D_ACTORINSTANCE* actor;
    T3D_REGIONDYNAMICINFO* contents;
    RegionRenderInfo* renderInfo;
    T3D_LIGHTINSTANCE* light;
    T3D_LIGHTDEFINITION* definition;
    T3D_COLOR* colors;
    unsigned int late;                  /* how long ago the light's next frame was due */
    float intensity;

    for (i = 0; i < s_iNumSavedRegions; i++) {
        entry = s_aSavedRegions[i];
        rgbModel = s_pCurrRenderContext->rgbModel;
        region = (T3D_REGION*)entry->owner;
        if (region->dynamicInfo->type != 0x27 && region->dynamicInfo->type != 0x29)     /* the two kinds that have lights */
            s_pCurrRenderContext->lightCount = 0;
        else {
            contents = region->dynamicInfo;
            s_pCurrRenderContext->lightCount = contents->numLights;
            s_pCurrRenderContext->lights = contents->lights;
        }
        renderInfo = region->renderInfo;
        if (renderInfo->type == 0x25) {      /* not a sky region */
            light = (T3D_LIGHTINSTANCE*)renderInfo->ambientLight;
            if (light) {                       /* the region's ambient light: its next frame, if that is due, and what it gives */
                definition = light->definition;
                if (definition->numFrames > 1) {
                    if (light->nextUpdateTime < s_pCurrWorld->time && !(light->flags & 8)) {  /* 8: suspended */
                        if (light->skipFrames) {
                            late = s_pCurrWorld->time - light->nextUpdateTime;
                            if (late > light->updateInterval * 16) {
                                light->currentFrame += late / light->updateInterval + 1;
                                light->currentFrame %= definition->numFrames;
                                late -= late / light->updateInterval * light->updateInterval;
                            } else {
                                while (late > light->updateInterval) {
                                    light->currentFrame++;
                                    if (light->currentFrame >= definition->numFrames)
                                        light->currentFrame = 0;
                                    late -= light->updateInterval;
                                }
                                light->currentFrame++;
                                if (light->currentFrame >= definition->numFrames)
                                    light->currentFrame = 0;
                            }
                            light->nextUpdateTime = s_pCurrWorld->time - late + light->updateInterval;
                        } else {
                            light->currentFrame++;
                            if (light->currentFrame >= definition->numFrames)
                                light->currentFrame = 0;
                            light->nextUpdateTime = light->updateInterval + s_pCurrWorld->time;
                        }
                    }
                    if (!rgbModel)
                        s_pCurrRenderContext->ambientIntensity = definition->intensity.list[light->currentFrame];
                    else if ((colors = definition->colors) != NULL) {
                        s_pCurrRenderContext->ambientRed = colors[light->currentFrame].red;
                        s_pCurrRenderContext->ambientGreen = colors[light->currentFrame].green;
                        s_pCurrRenderContext->ambientBlue = colors[light->currentFrame].blue;
                    } else {
                        intensity = definition->intensity.list[light->currentFrame];
                        s_pCurrRenderContext->ambientRed = intensity;
                        s_pCurrRenderContext->ambientGreen = intensity;
                        s_pCurrRenderContext->ambientBlue = intensity;
                    }
                } else if (!rgbModel)
                    s_pCurrRenderContext->ambientIntensity = definition->intensity.value;
                else if ((colors = definition->colors) != NULL) {
                    s_pCurrRenderContext->ambientRed = colors->red;
                    s_pCurrRenderContext->ambientGreen = colors->green;
                    s_pCurrRenderContext->ambientBlue = colors->blue;
                } else {
                    intensity = definition->intensity.value;
                    s_pCurrRenderContext->ambientRed = intensity;
                    s_pCurrRenderContext->ambientGreen = intensity;
                    s_pCurrRenderContext->ambientBlue = intensity;
                }
            } else {
                s_pCurrRenderContext->ambientIntensity = 1.0f;
                if (rgbModel) {
                    s_pCurrRenderContext->ambientRed = 1.0f;
                    s_pCurrRenderContext->ambientGreen = 1.0f;
                    s_pCurrRenderContext->ambientBlue = 1.0f;
                }
            }
            if (renderInfo->sprite) {
                if (entry->mesh)
                    _DeferD3DXMesh(entry);
                else {
                    s_pCurrRenderContext->sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)renderInfo->sprite;
                    if (*(int*)s_pCurrRenderContext->sprite == 0x48)     /* a DM sprite; else its definition */
                        s3dPaintRegionDMSprite2(s_pCurrWorld, s_pCurrRenderContext, region);
                    else if (g_bUseTnL == 1)
                        s3dPaintRegionDMSpriteDef2b(s_pCurrWorld, s_pCurrRenderContext, region);
                    else
                        s3dPaintRegionDMSpriteDef2(s_pCurrWorld, s_pCurrRenderContext, region);
                }
            }
        } else {
            s_pCurrRenderContext->ambientIntensity = 1.0f;
            if (rgbModel) {
                s_pCurrRenderContext->ambientRed = 1.0f;
                s_pCurrRenderContext->ambientGreen = 1.0f;
                s_pCurrRenderContext->ambientBlue = 1.0f;
            }
        }
        s_pCurrRenderContext->regionCount++;
    }
    s_iNumSavedRegions = 0;

    for (i = s_iNumSavedDMActors - 1; i >= 0; i--) {
        entry = s_aSavedDMActors[i].entry;
        s_pCurrRenderContext->sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)s_aSavedDMActors[i].sprite;
        s_pCurrRenderContext->levelOfDetail = s_aSavedDMActors[i].level;
        entry->visible = 1;
        actor = (T3D_ACTORINSTANCE*)entry->owner;
        region = WORLD_REGION(s_pCurrWorld, actor->location.regionNumber);
        if (region->dynamicInfo->type != 0x27 && region->dynamicInfo->type != 0x29)
            s_pCurrRenderContext->lightCount = 0;
        else {
            contents = region->dynamicInfo;
            s_pCurrRenderContext->lightCount = contents->numLights;
            s_pCurrRenderContext->lights = contents->lights;
        }
        if (((S3D_DMSPRITEINSTANCE*)s_pCurrRenderContext->sprite)->definition->data)
            s3dPaintDMSprite(s_pCurrWorld, s_pCurrRenderContext, &s_aSavedDMActors[i].number);
        else if (g_bUseTnL == 1)
            s3dPaintDMSprite2b(s_pCurrWorld, s_pCurrRenderContext, &s_aSavedDMActors[i].number);
        else
            s3dPaintDMSprite2(s_pCurrWorld, s_pCurrRenderContext, &s_aSavedDMActors[i].number);
    }
    s_iNumSavedDMActors = 0;

    for (i = s_iNumSavedActors - 1; i >= 0; i--) {
        entry = s_aSavedActors[i].entry;
        actor = (T3D_ACTORINSTANCE*)entry->owner;
        entry->visible = 1;
        s_pCurrRenderContext->sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)s_aSavedActors[i].sprite;
        region = WORLD_REGION(s_pCurrWorld, actor->location.regionNumber);
        if (region->dynamicInfo->type != 0x27 && region->dynamicInfo->type != 0x29)
            s_pCurrRenderContext->lightCount = 0;
        else {
            contents = region->dynamicInfo;
            s_pCurrRenderContext->lightCount = contents->numLights;
            s_pCurrRenderContext->lights = contents->lights;
        }
        switch (*(int*)s_pCurrRenderContext->sprite) {
        case 0x08:                          /* a blit sprite */
            _t3dPaintBlitSprite(s_pCurrWorld, s_pCurrRenderContext, &s_aSavedActors[i].number);
            break;
        case 0x0a:                          /* a 2D sprite */
            _t3dPaint2DSprite(s_pCurrWorld, s_pCurrRenderContext, &s_aSavedActors[i].number);
            break;
        case 0x14:                          /* a hierarchical sprite */
            s_pCurrRenderContext->levelOfDetail = s_aSavedActors[i].level;
            _t3dPaintHierarchicalSprite(s_pCurrWorld, s_pCurrRenderContext, actor);
            break;
        }
    }
    s_iNumSavedActors = 0;
}
