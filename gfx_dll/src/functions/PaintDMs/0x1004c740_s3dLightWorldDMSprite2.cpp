/* 0x1004c740 s3dLightWorldDMSprite2 (named as in the Mac and PPC clients, calculateMeshLighting_1004c740 here before): the color of
   each point in view of a DM sprite whose definition was made by s3dDefineDMSprite2: s3dTransformDominantLightsToRegionSpriteSpace 0x1004b9c0 first
   puts the lights that shine on the sprite's center into ObjLights 0x103cb120 (unNumDominantLightSources 0x103cb820 of them); each point starts from
   the sprite's constant ambient plus the world's two colors (specialAmbient + constantAmbient) and, when the definition has colors
   and flag 0x200000, the point's own color plus its alpha times the context's ambient, else the context's ambient; then each
   light adds its color times how much it faces the point (a directional light: times the alpha when there are colors; a point
   light: over the distance cubed). The sums go to the context's colors. s3dLightWorldDMSpriteDef2 0x1004cca0 does the same for a definition drawn as it
   is. */
/* The forms that decide the order of the instructions (found with c2trace): brackets round a float leave a step
   in the compiler's list that makes no code. The ones on nx, ny, nz, py and pz make the copies go through the FPU, and nz's
   keeps x's load behind its store, with px read before py. In the second loop, where fewer steps follow, py and pz need a
   second step each, (+(x)), to do the same; the same form in the first loop changes 9 bytes. inView++ comes first in the
   loop's step. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "RenderFunctions.h"
}

extern "C" {
extern S3D_OBJECTSPACELIGHT ObjLights[64];     /* 0x103cb120: the lights that shine on the sprite */
extern unsigned int unNumDominantLightSources;               /* 0x103cb820: how many */
void s3dTransformDominantLightsToRegionSpriteSpace(T3D_XYZ* center, S3D_OBJECTSPACELIGHT* lights);   /* 0x1004b9c0 */
}

extern "C" void s3dLightWorldDMSprite2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world)
{
    unsigned char* inView;
    S3D_DMSPRITEDEFINITION* definition;
    DMSpriteData2* data;
    S3D_PVERTEX2* point;
    S3D_PVERTEX2* end;
    T3D_RGBUNION* out;
    S3D_OBJECTSPACELIGHT* light;
    unsigned int count;
    unsigned int i;
    float red, green, blue;
    float baseRed, baseGreen, baseBlue;
    float ambientRed, ambientGreen, ambientBlue;
    float alpha;
    float nx, ny, nz;
    float px, py, pz;
    float dx, dy, dz;
    float dot, inverseDistance, d;
    int packedNormal;

    definition = sprite->definition;
    data = definition->data2;
    point = data->vertices;
    end = point + data->numVertices;
    out = context->colors;
    inView = context->pointsInView;
    s3dTransformDominantLightsToRegionSpriteSpace(&sprite->centerOffset, ObjLights);   /* 0x103cb120 */
    count = unNumDominantLightSources;   /* 0x103cb820 */
    if (definition->data2->numRGBColors && (definition->flags & 0x200000)) {
        ambientRed = context->ambientRed;
        ambientGreen = context->ambientGreen;
        ambientBlue = context->ambientBlue;
        baseRed = _t3dgGlobals.colorToFloat[sprite->constantAmbient.r];
        baseRed += _t3dgGlobals.colorToFloat[world->specialAmbient[2]];
        baseRed += _t3dgGlobals.colorToFloat[world->constantAmbient[2]];
        baseGreen = _t3dgGlobals.colorToFloat[sprite->constantAmbient.g];
        baseGreen += _t3dgGlobals.colorToFloat[world->specialAmbient[1]];
        baseGreen += _t3dgGlobals.colorToFloat[world->constantAmbient[1]];
        baseBlue = _t3dgGlobals.colorToFloat[sprite->constantAmbient.b];
        baseBlue += _t3dgGlobals.colorToFloat[world->specialAmbient[0]];
        baseBlue += _t3dgGlobals.colorToFloat[world->constantAmbient[0]];
        for (; point < end; inView++, point++, out++) {
            if (*inView) {
                packedNormal = (short)point->normal;
                nx = (_t3dgGlobals.normalToFloat[packedNormal & 0x1f]);
                ny = (_t3dgGlobals.normalToFloat[(packedNormal >> 5) & 0x1f]);
                nz = (_t3dgGlobals.normalToFloat[(packedNormal >> 10) & 0x1f]);
                px = point->position.x;
                py = (point->position.y);
                pz = (point->position.z);
                alpha = _t3dgGlobals.colorToFloat[point->alpha];
                red = baseRed;
                red += _t3dgGlobals.colorToFloat[point->red];
                red += alpha * ambientRed;
                green = baseGreen;
                green += _t3dgGlobals.colorToFloat[point->green];
                green += alpha * ambientGreen;
                blue = baseBlue;
                blue += _t3dgGlobals.colorToFloat[point->blue];
                blue += alpha * ambientBlue;
                for (i = 0, light = ObjLights; i < count; i++, light++) {   /* 0x103cb120 */
                    if (light->type == 0x1f) {
                        d = -(nz * light->position.z + nx * light->position.x + ny * light->position.y);
                        if (!(d > 0.0f))
                            continue;
                        d *= alpha;
                    } else {
                        dx = light->position.x - px;
                        dy = light->position.y - py;
                        dz = light->position.z - pz;
                        dot = dz * nz + dy * ny + dx * nx;
                        if (!(dot > 0.0f))
                            continue;
                        inverseDistance = t3dFloatInvSqrt(dz * dz + dy * dy + dx * dx);
                        d = inverseDistance * inverseDistance * inverseDistance * dot;
                    }
                    red += d * light->color.x;
                    green += d * light->color.y;
                    blue += d * light->color.z;
                }
                out->red.f = red;
                out->green.f = green;
                out->blue.f = blue;
            }
        }
    } else {
        ambientRed = context->ambientRed;
        ambientRed += _t3dgGlobals.colorToFloat[sprite->constantAmbient.r];
        ambientRed += _t3dgGlobals.colorToFloat[world->specialAmbient[2]];
        ambientRed += _t3dgGlobals.colorToFloat[world->constantAmbient[2]];
        ambientGreen = context->ambientGreen;
        ambientGreen += _t3dgGlobals.colorToFloat[sprite->constantAmbient.g];
        ambientGreen += _t3dgGlobals.colorToFloat[world->specialAmbient[1]];
        ambientGreen += _t3dgGlobals.colorToFloat[world->constantAmbient[1]];
        ambientBlue = context->ambientBlue;
        ambientBlue += _t3dgGlobals.colorToFloat[sprite->constantAmbient.b];
        ambientBlue += _t3dgGlobals.colorToFloat[world->specialAmbient[0]];
        ambientBlue += _t3dgGlobals.colorToFloat[world->constantAmbient[0]];
        for (; point < end; inView++, point++, out++) {
            if (*inView) {
                packedNormal = (short)point->normal;
                nx = (_t3dgGlobals.normalToFloat[packedNormal & 0x1f]);
                ny = (_t3dgGlobals.normalToFloat[(packedNormal >> 5) & 0x1f]);
                nz = (_t3dgGlobals.normalToFloat[(packedNormal >> 10) & 0x1f]);
                px = point->position.x;
                py = (+(point->position.y));
                pz = (+(point->position.z));
                red = ambientRed;
                green = ambientGreen;
                blue = ambientBlue;
                for (i = 0, light = ObjLights; i < count; i++, light++) {   /* 0x103cb120 */
                    if (light->type == 0x1f) {
                        d = -(nz * light->position.z + nx * light->position.x + ny * light->position.y);
                        if (!(d > 0.0f))
                            continue;
                    } else {
                        dx = light->position.x - px;
                        dy = light->position.y - py;
                        dz = light->position.z - pz;
                        dot = dz * nz + dy * ny + dx * nx;
                        if (!(dot > 0.0f))
                            continue;
                        inverseDistance = t3dFloatInvSqrt(dz * dz + dy * dy + dx * dx);
                        d = inverseDistance * inverseDistance * inverseDistance * dot;
                    }
                    red += d * light->color.x;
                    green += d * light->color.y;
                    blue += d * light->color.z;
                }
                out->red.f = red;
                out->green.f = green;
                out->blue.f = blue;
            }
        }
    }
}
