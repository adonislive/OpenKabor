/* 0x1004da40 s3dLightObjectDMSprite2 (named as in the Mac and PPC clients, calculateMeshLighting_1004da40 here before): lights the points of
   a DM sprite whose definition was made by s3dDefineDMSprite2. s3dTransformDominantLightsToObjectSpriteSpace 0x1004bb40 first puts the lights that
   shine on the sprite into ObjLights 0x103cb120 (unNumDominantLightSources 0x103cb820 of them); then each point in view gets the sprite's constant
   ambient plus the world's two colors, plus either the render context's ambient times ambientScale or, under a DM RGB track whose definition has flag
   0x800000, the track's color now and the context's ambient times the color's fourth byte, plus what each light gives along the point's normal: a
   directional light (0x1f) its color times the normal against its direction (times the fourth byte under the track), a point light its color
   times the normal against the way to it over the cube of the distance. The sums go to the context's colors. */
/* The forms that decide the order of the instructions and the registers, the first two as in 0x1004cca0:
   - Brackets round a float leave a step in the compiler's list that makes no code: on nx, ny, nz, py and pz, with px read
     before py, and a second step, (+(x)), on py and pz in the second loop.
   - inView++ comes first in both loops' steps.
   - Branch B's sums start with (context->ambient..), in brackets, so that the context's value is loaded first.
   - `definition` is read once and used twice, and there is no local for definition->data2: values used once take eax, ecx and edx in
     turn, those used twice stand outside that turn, and the DLL's turn starts at the context's colors. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "RenderFunctions.h"
}

extern "C" {
extern S3D_OBJECTSPACELIGHT ObjLights[64];     /* 0x103cb120: the lights that shine on the sprite */
extern unsigned int unNumDominantLightSources;               /* 0x103cb820: how many */
void s3dTransformDominantLightsToObjectSpriteSpace(S3D_DMSPRITEINSTANCE* sprite, S3D_OBJECTSPACELIGHT* lights, float scale,
        float (*worldToSprite)[3], float (*axes)[3]);                                                /* 0x1004bb40 */
}

extern "C" void s3dLightObjectDMSprite2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world, float scale,
                                               float (*worldToSprite)[3], float (*axes)[3], float ambientScale)
{
    S3D_DMSPRITEDEFINITION* definition;
    unsigned char* inView;
    S3D_PVERTEX2* point;
    S3D_PVERTEX2* end;
    T3D_RGBUNION* out;
    T3D_RGB* color;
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
    point = definition->data2->vertices;
    end = point + definition->data2->numVertices;
    out = context->colors;
    inView = context->pointsInView;
    s3dTransformDominantLightsToObjectSpriteSpace(sprite, ObjLights, scale, worldToSprite, axes);   /* 0x103cb120 */
    count = unNumDominantLightSources;   /* 0x103cb820 */
    if (sprite->dmRGBTrack && (sprite->dmRGBTrack->definition->flags & 0x800000)) {
        color = (T3D_RGB*)sprite->dmRGBTrack->definition->frames[sprite->dmRGBTrack->timing.currentFrame];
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
        for (; point < end; inView++, point++, out++, color++) {
            if (*inView) {
                packedNormal = (short)point->normal;
                nx = (_t3dgGlobals.normalToFloat[packedNormal & 0x1f]);
                ny = (_t3dgGlobals.normalToFloat[(packedNormal >> 5) & 0x1f]);
                nz = (_t3dgGlobals.normalToFloat[(packedNormal >> 10) & 0x1f]);
                px = point->position.x;
                py = (point->position.y);
                pz = (point->position.z);
                alpha = _t3dgGlobals.colorToFloat[color->a];
                red = baseRed;
                red += _t3dgGlobals.colorToFloat[color->r];
                red += alpha * ambientRed;
                green = baseGreen;
                green += _t3dgGlobals.colorToFloat[color->g];
                green += alpha * ambientGreen;
                blue = baseBlue;
                blue += _t3dgGlobals.colorToFloat[color->b];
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
        ambientRed = (context->ambientRed) * ambientScale;
        ambientRed += _t3dgGlobals.colorToFloat[sprite->constantAmbient.r];
        ambientRed += _t3dgGlobals.colorToFloat[world->specialAmbient[2]];
        ambientRed += _t3dgGlobals.colorToFloat[world->constantAmbient[2]];
        ambientGreen = (context->ambientGreen) * ambientScale;
        ambientGreen += _t3dgGlobals.colorToFloat[sprite->constantAmbient.g];
        ambientGreen += _t3dgGlobals.colorToFloat[world->specialAmbient[1]];
        ambientGreen += _t3dgGlobals.colorToFloat[world->constantAmbient[1]];
        ambientBlue = (context->ambientBlue) * ambientScale;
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
