/* 0x1005fa20 t3dRenderPartialScene: draws what a camera sees of the world: the sky, the regions in view with the actors in them, the
   particle clouds, what was put off till last, and the spell effects, which it also moves on. A region's light and the light the player's
   own actor carries (its torch) go through their brightness or color steps by the time that has passed, as in _t3dRenderArrays 0x1007dea0.
   Gives 0 after a full picture; 1 for a world without regions (only the frame rate and the 2D items are drawn then) and when the camera's
   region has no render info of type 0x25 (nothing is drawn then); -1 when the camera's axes can't be worked out (a picture without a
   size, or a halfViewAngle below 1 or from 128 on); -4000 when BeginScene fails; else the number below 0 that a drawing function gave.
   The two -1 for no memory never come: t3dAllocateMemory 0x10081140 ends the program instead.
   Left out are the actor the camera goes with (associatedActorNumber), actors with flag 0x40000000 and, in regions beyond the camera's
   actorYon, all actors whose userData isn't 4. With g_bUseUmbra t3dDPVSRenderRegions 0x1007eaf0 draws the regions and actors instead.
   The DLL's own mistakes: for a region's light or the torch with several frames, skipFrames and an update interval of 0 it divides by 0,
   which ends the game; and it doesn't ask whether a region has an ambient light at all, as _t3dRenderArrays 0x1007dea0 does: without one
   it reads near address 0, which ends the game too.
   What the match needs, though it looks odd:
   - `delay` is set before `late`, and there are brackets around the product in solidFillDistance. Both decide the order of time - late + delay:
     the compiler sorts a sum's terms by its own numbers, and a pair of brackets early in the function moves the time's number;
   - the first test of the collecting loop is on the list, not on `number`. That gives `number` one use less, and `world` gets ebx;
   - both light steps take the remainder with light->definition->numFrames, the rest of each with `definition`;
   - after a failure the function ends the scene and returns by itself. The compiler joins that with the same lines at the end. */
// COMPILE_FLAGS: /O2
#include "Render.h"
extern "C" {
#include "Mfloat.h"
#include "World.h"
#include "Zoneapi.h"
#include "Lightapi.h"
#include "Dmsprite.h"
#include "Pcloud.h"
}

struct T3D_SKY;

struct T3DDrawItem {                    /* an actor that is to be drawn, in the render context's drawItems; our name */
    unsigned int* number;               /* where its number is in the region's list */
    float distance;                     /* 0x04: along the way the camera looks */
    T3D_ACTORINSTANCE* actor;           /* 0x08 */
    int level;                          /* 0x0C: which of the actor's sprites (_t3dGetSpriteIndexForActor 0x1005eaa0) */
    T3D_HIERARCHICALSPRITEINSTANCE* sprite;     /* 0x10: of any type; its first int says which */
};

extern "C" {
void t3dClearRenderTables(void);                                                        /* 0x10064b30 */
int t3dComputeCameraWorldToEyeCoefficients(T3D_CAMERA* camera);                          /* 0x10041aa0 */
void _setD3DMatrixPipe(T3D_CAMERA* camera, T3D_RENDERCONTEXT* context);                  /* 0x10064880 */
void t3dSetCameraFrustum(T3D_CAMERA* camera, Frustum* frustum);                              /* 0x10041df0 */
void s3dSetActorFrustum(T3D_CAMERA* camera, Frustum* frustum);                               /* 0x10041f90 */
int t3dPaintSky(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_SKY* sky);               /* 0x10063a00 */
int s3dDecodePVSForRegion(T3D_WORLD* world, unsigned int number);                  /* 0x100283b0 */
void _t3dRenderRadialFlora(T3D_RENDERCONTEXT* context);                                  /* 0x10041250 */
void t3dDPVSRenderRegions(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_CAMERA* camera);     /* 0x1007eaf0 */
int _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius);   /* 0x10043480 */
int _s3dClipWorldSpaceSphericalWithFarPlane(Frustum* frustum, T3D_XYZ* center, float radius);     /* 0x100434f0 */
int s3dPaintRegionDMSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_REGION* region);        /* 0x10049f70 */
int s3dPaintRegionDMSprite2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_REGION* region);       /* 0x1004a0f0 */
int s3dPaintRegionDMSpriteDef2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_REGION* region);    /* 0x1004a2b0 */
int _t3dPaintHierarchicalSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor);                     /* 0x100442b0 */
unsigned int _t3dGetSpriteIndexForActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, float* from);   /* 0x1005eaa0 */
int _t3dPaintBlitSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);      /* 0x10041780 */
int _t3dPaint2DSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);        /* 0x10046c00 */
int s3dPaintDMSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);         /* 0x100484f0 */
int s3dPaintDMSprite2(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number);        /* 0x100489f0 */
int t3dPaintParticleCloud(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_PARTICLECLOUDINSTANCE** pcloud);   /* 0x1005b160 */
int _t3dParticleSystemProcessFrame(T3D_WORLD* world, T3D_CAMERA* camera);           /* 0x1005a430 */
int _t3dParticleSystemRender(void);                                                     /* 0x1005a470 */
int t3dDoFPSOverlay(T3D_RENDERCONTEXT* context);                                         /* 0x10069b70 */
void t3dClearDevRFrameLinks(void);                                                      /* 0x10064c80 */
}

extern "C" int t3dRenderPartialScene(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_CAMERA* camera, T3D_SKY* sky)
{
    int result;
    Frustum actorFrustum;
    D3DVIEWPORT8 viewport;
    T3DDrawItem* items;
    T3DDrawItem* item;
    T3DDrawItem* lastItem;
    ArcTanTreeNode* tangents;
    T3D_ACTORINSTANCE** actors;
    T3D_ACTORINSTANCE* actor;
    T3D_REGION* region;
    T3D_REGION* here;
    T3D_REGIONDYNAMICINFO* contents;
    RegionRenderInfo* renderInfo;
    T3D_POINTLIGHT* pointLight;
    T3D_LIGHTINSTANCE* light;
    T3D_LIGHTDEFINITION* definition;
    T3D_COLOR* colors;
    T3D_XYZ* center;
    unsigned int n;
    T3D_PARTICLECLOUDINSTANCE** entry;
    unsigned int* number;
    unsigned int* last;
    unsigned int i;
    unsigned int late;
    unsigned int delay;
    int actorNumber;
    int rgbModel;
    int bWireframe;
    int inside;
    int behind;
    int count;
    float nearZ, farZ;
    float x, y, z;
    float lookX, lookY, lookZ;
    float tangent, scale;
    float intensity;

    result = 1;
    items = (T3DDrawItem*)context->drawItems;
    rgbModel = context->rgbModel;
    t3dClearRenderTables();
    if (t3dComputeCameraWorldToEyeCoefficients(camera) < 0) {
        result = -1;
        goto end;
    }
    _setD3DMatrixPipe(camera, context);
    context->left = camera->renderWindowLeft;
    context->top = camera->renderWindowTop;
    context->cotangentX = camera->cotangentX;
    context->cotangentY = camera->cotangentY;
    context->field_188 = camera->field_40;
    context->renderBuffer = camera->renderBuffer;
    nearZ = camera->hither;
    farZ = camera->yon;
    context->nearZ = nearZ;
    context->scaleZ = camera->scaleZ;
    context->farZ = farZ;
    context->field_43C = 0;
    context->worldToEye[0][0] = camera->worldToEye[0][0];
    context->worldToEye[0][1] = camera->worldToEye[0][1];
    context->worldToEye[0][2] = camera->worldToEye[0][2];
    context->worldToEye[1][0] = camera->worldToEye[1][0];
    context->worldToEye[1][1] = camera->worldToEye[1][1];
    context->worldToEye[1][2] = camera->worldToEye[1][2];
    context->worldToEye[2][0] = camera->worldToEye[2][0];
    context->worldToEye[2][1] = camera->worldToEye[2][1];
    context->worldToEye[2][2] = camera->worldToEye[2][2];
    context->worldToClipX[0] = camera->worldToClipX[0];
    context->worldToScreenX[0] = camera->worldToScreenX[0];
    context->worldToClipX[1] = camera->worldToClipX[1];
    context->worldToScreenX[1] = camera->worldToScreenX[1];
    context->worldToClipX[2] = camera->worldToClipX[2];
    context->worldToScreenX[2] = camera->worldToScreenX[2];
    context->worldToClipY[0] = camera->worldToClipY[0];
    context->worldToScreenY[0] = camera->worldToScreenY[0];
    context->worldToClipY[1] = camera->worldToClipY[1];
    context->worldToScreenY[1] = camera->worldToScreenY[1];
    context->worldToClipY[2] = camera->worldToClipY[2];
    context->worldToScreenY[2] = camera->worldToScreenY[2];
    context->viewCotangentY = camera->viewCotangentY;
    context->viewCotangentX = camera->viewCotangentX;
    context->viewCotangentProduct = camera->viewCotangentProduct;
    context->inverseCotangentXSquared = camera->inverseCotangentXSquared;
    context->inverseCotangentYSquared = camera->inverseCotangentYSquared;
    context->width = camera->renderBufferWidth;
    context->height = camera->renderBufferHeight;
    context->scaleX = camera->scaleX;
    context->scaleY = camera->scaleY;
    context->texture2Texture4Area = context->height * context->texture2Texture4Proportion * context->width;
    context->solidFillDistance = ((farZ - nearZ) * context->texture2TexturedProportion) + nearZ;
    actors = (T3D_ACTORINSTANCE**)world->actorInstanceList;
    tangents = t3dg_pMathVars->arcTanTree;
    context->time = world->time;
    context->polygonCount = 0;
    context->regionCount = 0;
    if (world->numRegions > 0)
        here = WORLD_REGION(world, camera->regionNumber);
    context->minusCameraX = x = -camera->position.x;
    context->minusCameraY = y = -camera->position.y;
    context->minusCameraZ = z = -camera->position.z;
    if (world->numRegions > 0) {
        actorNumber = camera->associatedActorNumber;
        if (actorNumber < 0) {
            context->torchRed = 0.0f;
            if (rgbModel) {
                context->torchGreen = 0.0f;
                context->torchBlue = 0.0f;
            }
            context->torchPointLight = 0;
        } else {
            pointLight = (T3D_POINTLIGHT*)actors[actorNumber]->pointLight;
            context->torchPointLight = pointLight;
            if (pointLight) {
                light = pointLight->light;
                definition = light->definition;
                if (definition->numFrames > 1) {
                    if (light->nextUpdateTime < world->time && !(light->flags & 8)) {
                        if (light->skipFrames) {
                            delay = light->updateInterval;
                            late = world->time - light->nextUpdateTime;
                            if (late > delay * 16) {
                                light->currentFrame += late / delay + 1;
                                light->currentFrame %= light->definition->numFrames;
                                late -= late / delay * delay;
                            } else {
                                while (late > delay) {
                                    light->currentFrame++;
                                    if (light->currentFrame >= definition->numFrames)
                                        light->currentFrame = 0;
                                    late -= delay;
                                }
                                light->currentFrame++;
                                if (light->currentFrame >= definition->numFrames)
                                    light->currentFrame = 0;
                            }
                            light->nextUpdateTime = world->time - late + delay;
                        } else {
                            light->currentFrame++;
                            if (light->currentFrame >= definition->numFrames)
                                light->currentFrame = 0;
                            light->nextUpdateTime = light->updateInterval + world->time;
                        }
                    }
                    if (!rgbModel)
                        context->torchRed = definition->intensity.list[light->currentFrame];
                    else if ((colors = definition->colors) != NULL) {
                        context->torchRed = colors[light->currentFrame].red;
                        context->torchGreen = colors[light->currentFrame].green;
                        context->torchBlue = colors[light->currentFrame].blue;
                    } else {
                        intensity = definition->intensity.list[light->currentFrame];
                        context->torchRed = intensity;
                        context->torchGreen = intensity;
                        context->torchBlue = intensity;
                    }
                } else if (!rgbModel)
                    context->torchRed = definition->intensity.value;
                else if ((colors = definition->colors) != NULL) {
                    context->torchRed = colors->red;
                    context->torchGreen = colors->green;
                    context->torchBlue = colors->blue;
                } else {
                    intensity = definition->intensity.value;
                    context->torchRed = intensity;
                    context->torchGreen = intensity;
                    context->torchBlue = intensity;
                }
                scale = pointLight->radiusOfInfluence * pointLight->radiusOfInfluence * 0.05f;
                if (!rgbModel)
                    context->torchRed *= scale;
                else {
                    context->torchRed *= scale;
                    context->torchGreen *= scale;
                    context->torchBlue *= scale;
                }
            } else {
                context->torchRed = 0.0f;
                if (rgbModel) {
                    context->torchGreen = 0.0f;
                    context->torchBlue = 0.0f;
                }
            }
        }
        if (here->renderInfo->type != 0x25)
            goto end;
        lookX = context->worldToEye[0][2];
        lookY = context->worldToEye[1][2];
        lookZ = context->worldToEye[2][2];
        t3dSetCameraFrustum(camera, &context->frustum);
        if (camera->actorYon > 0.0f)
            s3dSetActorFrustum(camera, &actorFrustum);
        tangent = tangents[(int)camera->halfViewAngle].tangent;     /* a fraction is cut off (t3dComputeCameraWorldToEyeCoefficients) */
        scale = tangent / camera->aspectRatio;
        context->viewSlopeX = tangent;
        context->viewSlopeY = scale;
        context->clipRadiusFactorX = tangent * tangent + 1.0f;
        context->clipRadiusFactorY = scale * scale + 1.0f;
        if (context->fogControl != 2)
            context->fogStartDistance = 0.0f;
        else
            context->fogStartDistance = context->noFogDistance;
    }
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        if (g_bForceClear == 1) {
            _t3dgGlobals.device.pD3DDevice8->GetViewport(&viewport);
            _t3dgGlobals.device.pD3DDevice8->SetViewport(&_t3dgGlobals.device.viewport);
            if (_t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0, 1.0f, 0))
                _t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET, 0, 1.0f, 0);
            _t3dgGlobals.device.pD3DDevice8->SetViewport(&viewport);
        }
        if (!sky) {
            if (_t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, _t3dgGlobals.device.fogColor, 1.0f, 0))
                _t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET, _t3dgGlobals.device.fogColor, 1.0f, 0);
        } else
            _t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_ZBUFFER, 0, 1.0f, 0);
        if (_t3dgGlobals.device.pD3DDevice8->BeginScene()) {
            result = -4000;
            goto end;
        }
        break;
    }
    if (world->numRegions > 0) {
        if (farZ == 5000.0f)            /* as on the character selection screen (EQ_CharSelS::draw 0x004490ef): its first 2D item lies behind */
            _t3dRenderDeferred2DItems(1);
        if (sky)
            t3dPaintSky(world, context, sky);
        if (s3dDecodePVSForRegion(world, camera->regionNumber)) {
            result = -1;
            goto end;
        }
        if (t3d_unNumBoundPointLights) {
            for (i = 0; i < world->maxPointLights; i++) {
                pointLight = (T3D_POINTLIGHT*)world->pointLightList[i];
                if ((unsigned int)pointLight > world->maxPointLights && pointLight->boundActor)     /* not a free place (World.h) */
                    t3dUpdateBoundPointLight(world, pointLight);
            }
        }
        bWireframe = (context->userDefinedRenderMethods[0] & 3) == 2;           /* (render method: Renderinfo.h) */
        if (bWireframe)
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
        _t3dRenderRadialFlora(context);
        if (g_bUseUmbra)
            t3dDPVSRenderRegions(world, context, camera);
        else {
            for (n = 0; n < world->numVisibleRegions; n++) {
                region = WORLD_REGION(world, world->visibleRegionNumbers[n]);
                center = &region->boundingSphere.center;
                inside = _t3dClipWorldSpaceSpherical(&context->frustum, center, region->boundingSphere.radius);
                if (inside == -1)
                    continue;
                if (camera->actorYon > 0.0f)
                    behind = _s3dClipWorldSpaceSphericalWithFarPlane(&actorFrustum, center, region->boundingSphere.radius);
                else
                    behind = 0;
                context->regionClipFlags = inside;
                context->clipFlags = inside;
                context->regionCount++;
                contents = region->dynamicInfo;
                switch (contents->type) {
                case 0x27:
                case 0x29:
                    context->lightCount = contents->numLights;
                    context->lights = contents->lights;
                    break;
                default:
                    context->lightCount = 0;
                    break;
                }
                renderInfo = region->renderInfo;
                if (renderInfo->type == 0x25) {
                    light = (T3D_LIGHTINSTANCE*)renderInfo->ambientLight;
                    definition = light->definition;
                    if (definition->numFrames > 1) {
                        if (light->nextUpdateTime < world->time && !(light->flags & 8)) {
                            if (light->skipFrames) {
                                delay = light->updateInterval;
                                late = world->time - light->nextUpdateTime;
                                if (late > delay * 16) {
                                    light->currentFrame += late / delay + 1;
                                    light->currentFrame %= light->definition->numFrames;
                                    late -= late / delay * delay;
                                } else {
                                    while (late > delay) {
                                        light->currentFrame++;
                                        if (light->currentFrame >= definition->numFrames)
                                            light->currentFrame = 0;
                                        late -= delay;
                                    }
                                    light->currentFrame++;
                                    if (light->currentFrame >= definition->numFrames)
                                        light->currentFrame = 0;
                                }
                                light->nextUpdateTime = world->time - late + delay;
                            } else {
                                light->currentFrame++;
                                if (light->currentFrame >= definition->numFrames)
                                    light->currentFrame = 0;
                                light->nextUpdateTime = light->updateInterval + world->time;
                            }
                        }
                        if (!rgbModel)
                            context->ambientIntensity = definition->intensity.list[light->currentFrame];
                        else if ((colors = definition->colors) != NULL) {
                            context->ambientRed = colors[light->currentFrame].red;
                            context->ambientGreen = colors[light->currentFrame].green;
                            context->ambientBlue = colors[light->currentFrame].blue;
                        } else {
                            intensity = definition->intensity.list[light->currentFrame];
                            context->ambientRed = intensity;
                            context->ambientGreen = intensity;
                            context->ambientBlue = intensity;
                        }
                    } else if (!rgbModel)
                        context->ambientIntensity = definition->intensity.value;
                    else if ((colors = definition->colors) != NULL) {
                        context->ambientRed = colors->red;
                        context->ambientGreen = colors->green;
                        context->ambientBlue = colors->blue;
                    } else {
                        intensity = definition->intensity.value;
                        context->ambientRed = intensity;
                        context->ambientGreen = intensity;
                        context->ambientBlue = intensity;
                    }
                    if (renderInfo->sprite) {
                        context->sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)renderInfo->sprite;
                        if (*(int*)context->sprite == 0x48) {
                            if (((S3D_DMSPRITEINSTANCE*)context->sprite)->definition->data)
                                result = s3dPaintRegionDMSprite(world, context, region);
                            else
                                result = s3dPaintRegionDMSprite2(world, context, region);
                        } else
                            result = s3dPaintRegionDMSpriteDef2(world, context, region);
                        if (result < 0)
                            goto fail;
                    }
                } else {
                    context->ambientIntensity = 1.0f;
                    if (rgbModel) {
                        context->ambientRed = 1.0f;
                        context->ambientGreen = 1.0f;
                        context->ambientBlue = 1.0f;
                    }
                }
                contents = region->dynamicInfo;
                switch (contents->type) {
                case 0x27:
                case 0x29:
                    break;
                default:
                    continue;
                }
                context->lightCount = contents->numLights;
                context->lights = contents->lights;
                if (contents->numActors > (unsigned int)context->maxDrawItems) {
                    items = (T3DDrawItem*)t3dAllocateMemory(contents->numActors * sizeof(T3DDrawItem));
                    if (!items) {
                        result = -1;
                        goto fail;
                    }
                    t3dFreeMemory(context->drawItems);
                    context->drawItems = items;
                    context->maxDrawItems = contents->numActors;
                }
                count = 0;
                last = contents->actorNumbers + contents->numActors;
                number = contents->actorNumbers;
                if (contents->actorNumbers < last)
                    for (; number < last; number++) {
                        if (*number == (unsigned int)actorNumber)
                            continue;
                        actor = actors[*number];
                        if (actor->flags & 0x40000000)
                            continue;
                        if (behind == -1 && ((unsigned int)actor->userData > 0x10 || (unsigned int)actor->userData != 4))
                            continue;
                        items[count].number = number;
                        items[count].actor = actor;
                        items[count].level = _t3dGetSpriteIndexForActor(world, actor, &camera->position.x);
                        items[count].sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)actor->sprites[items[count].level];
                        items[count].distance = (z + actor->location.position.z) * lookZ + (y + actor->location.position.y) * lookY
                                              + (x + actor->location.position.x) * lookX;
                        count++;
                    }
                context->numDrawItems = count;
                context->drawItemIndex = 0;
                lastItem = (T3DDrawItem*)context->drawItems + count;
                for (item = items; item < lastItem; item++) {
                    number = item->number;
                    context->sprite = item->sprite;
                    switch (*(int*)context->sprite) {
                    case 0x00:
                    case 0x0C:                  /* no sprite, and a 3D sprite: not drawn */
                        break;
                    case 0x08:
                        result = _t3dPaintBlitSprite(world, context, number);
                        if (result < 0)
                            goto fail;
                        break;
                    case 0x0A:
                        result = _t3dPaint2DSprite(world, context, number);
                        if (result < 0)
                            goto fail;
                        break;
                    case 0x48:
                        context->levelOfDetail = item->level;
                        if (((S3D_DMSPRITEINSTANCE*)context->sprite)->definition->data) {
                            result = s3dPaintDMSprite(world, context, number);
                            if (result < 0)
                                goto fail;
                        } else {
                            result = s3dPaintDMSprite2(world, context, number);
                            if (result < 0)
                                goto fail;
                        }
                        break;
                    case 0x14:
                        context->levelOfDetail = item->level;
                        result = _t3dPaintHierarchicalSprite(world, context, (T3D_ACTORINSTANCE*)world->actorInstanceList[*number]);
                        if (result < 0)
                            goto fail;
                        break;
                    default:
                        DebugBreak();
                        break;
                    }
                    context->drawItemIndex++;
                }
            }
        }
        g_iNumPClouds = 0;
        g_iNumPCloudsRendered = 0;
        g_iNumPCloudSprites = 0;
        for (i = 0; i < world->maxParticleCloudInstances; i++) {
            entry = (T3D_PARTICLECLOUDINSTANCE**)&world->particleCloudInstanceList[i];
            if ((unsigned int)*entry > world->maxParticleCloudInstances && (*entry)->type == 0x4D) {      /* a cloud, not a free place */
                T3D_PARTICLECLOUDINSTANCE* cloud = (T3D_PARTICLECLOUDINSTANCE*)world->particleCloudInstanceList[i];

                g_iNumPClouds++;
                if (!(cloud->flags & 0x40)                  /* 0x40: not to be drawn */
                    && !t3dPaintParticleCloud(world, context, &cloud))
                    g_iNumPCloudsRendered++;
            }
        }
        _RenderD3DXMeshes(0);               /* first the solid faces */
        _t3dRenderBuffer(0);
        t3dRenderDeferredPolygons();
        t3dRenderTransDeferredPolygons();   /* then those with holes */
        _RenderD3DXMeshes(1);
        _t3dRenderBuffer(1);
        t3dRenderTranslDeferredPolygons();  /* the see-through ones last */
        _RenderD3DXMeshes(2);
        _t3dRenderBuffer(3);
        result = _t3dParticleSystemProcessFrame(world, camera);
        if (result < 0)
            goto fail;
        result = _t3dParticleSystemRender();
        if (result < 0) {
fail:
            if (bWireframe)
                _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
            _t3dgGlobals.device.pD3DDevice8->EndScene();
            t3dClearDevRFrameLinks();
            return result;
        }
        if (bWireframe)
            _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    }
    if (_t3dgGlobals.device.bFPSEnabled)
        t3dDoFPSOverlay(context);
    _t3dRenderDeferred2DItems(0);
    t3dSelectTexture(NULL);
    g_bRenderSceneCalled = 1;
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
end:
        _t3dgGlobals.device.pD3DDevice8->EndScene();
        break;
    }
    t3dClearDevRFrameLinks();
    return result;
}
