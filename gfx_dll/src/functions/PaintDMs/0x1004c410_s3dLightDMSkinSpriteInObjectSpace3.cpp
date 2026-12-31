/* 0x1004c410 s3dLightDMSkinSpriteInObjectSpace3 (named as in the Mac and PPC clients, processSpriteVertexLighting here before): the color of
   each point in view of a DM sprite whose definition was made by s3dDefineDMSprite2 and whose points hang on the dags of a hierarchical
   sprite (s3dPaintSkinDMSprite2 0x1004a940): the definition's skinRuns lists the points in runs, each run with its dag; for each run
   s3dTransformDominantLightsToDAGSpace 0x1004b750 puts the lights that shine on that dag into a local list (unNumDominantLightSources 0x103cb820 of
   them); each point starts from the context's ambient times the scaled ambient, plus the sprite's constant ambient and the world's two colors
   (specialAmbient + constantAmbient), and each light adds its color times how much it faces the point (a directional light), or that over the
   distance cubed (a point light). The sums go to the context's colors. */
/* The forms that decide the order of the instructions, the registers and the stack slots, the first three as in
   0x1004cca0 and 0x1004da40:
   - Brackets round a float leave a step in the compiler's list that makes no code: on nx, ny, nz, py and pz, with px read
     before py, and a second step, (+(x)), on py and pz. The sums start with (context->ambient..), in brackets.
   - inView++ comes first of the pointers in the loop's step.
   - `definition` is read once and used three times, with no local for definition->data2; the run pointer is set there, not in the loop.
   - Both kinds of light add to red, green and blue themselves; the compiler merges the two copies, but the uses count, and
     the most used locals get the slots nearest esp. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Zoneapi.h"
#include "RenderFunctions.h"
}

extern "C" {
extern unsigned int unNumDominantLightSources;               /* 0x103cb820: how many lights */
void s3dTransformDominantLightsToDAGSpace(S3D_DMSPRITEINSTANCE* sprite, T3D_DAG* dag, float scale, float ambient,
                                    S3D_OBJECTSPACELIGHT* lights);                              /* 0x1004b750 */
}

extern "C" void s3dLightDMSkinSpriteInObjectSpace3(S3D_DMSPRITEINSTANCE* sprite, T3D_HIERARCHICALSPRITEINSTANCE* hsprite, T3D_ACTORINSTANCE* actor,
                                            T3D_RENDERCONTEXT* context, T3D_WORLD* world, float ambient)
{
    S3D_OBJECTSPACELIGHT lights[3];     /* s3dPaintSkinDMSprite2 has at most 3 picked */
    unsigned char* inView;
    S3D_DMSPRITEDEFINITION* definition;
    DMSkinRun* group;
    S3D_PVERTEX2* point;
    S3D_PVERTEX2* end;
    T3D_RGBUNION* out;
    S3D_OBJECTSPACELIGHT* light;
    unsigned int count;
    unsigned int i;
    unsigned int n;
    float inverseScale;
    float red, green, blue;
    float ambientRed, ambientGreen, ambientBlue;
    float nx, ny, nz;
    float px, py, pz;
    float dx, dy, dz;
    float dot, inverseDistance, d;
    int packedNormal;

    inverseScale = 1.0f / actor->scaleFactor;
    definition = sprite->definition;
    point = definition->data2->vertices;
    end = point + definition->data2->numVertices;
    group = definition->data2->skinRuns;
    out = context->colors;
    inView = context->pointsInView;
    count = unNumDominantLightSources;   /* 0x103cb820 */
    ambientRed = (context->ambientRed) * ambient;
    ambientRed += _t3dgGlobals.colorToFloat[sprite->constantAmbient.r];
    ambientRed += _t3dgGlobals.colorToFloat[world->specialAmbient[2]];
    ambientRed += _t3dgGlobals.colorToFloat[world->constantAmbient[2]];
    ambientGreen = (context->ambientGreen) * ambient;
    ambientGreen += _t3dgGlobals.colorToFloat[sprite->constantAmbient.g];
    ambientGreen += _t3dgGlobals.colorToFloat[world->specialAmbient[1]];
    ambientGreen += _t3dgGlobals.colorToFloat[world->constantAmbient[1]];
    ambientBlue = (context->ambientBlue) * ambient;
    ambientBlue += _t3dgGlobals.colorToFloat[sprite->constantAmbient.b];
    ambientBlue += _t3dgGlobals.colorToFloat[world->specialAmbient[0]];
    ambientBlue += _t3dgGlobals.colorToFloat[world->constantAmbient[0]];
    for (; point < end; group++) {
        n = group->count;
        s3dTransformDominantLightsToDAGSpace(sprite, &hsprite->dags[group->dag], inverseScale, ambient, lights);
        for (; n; n--, inView++, point++, out++) {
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
                for (i = 0, light = lights; i < count; i++, light++) {
                    if (light->type == 0x1f) {
                        d = -(nz * light->position.z + nx * light->position.x + ny * light->position.y);
                        if (!(d > 0.0f))
                            continue;
                        red += d * light->color.x;
                        green += d * light->color.y;
                        blue += d * light->color.z;
                    } else {
                        dx = light->position.x - px;
                        dy = light->position.y - py;
                        dz = light->position.z - pz;
                        dot = dz * nz + dy * ny + dx * nx;
                        if (!(dot > 0.0f))
                            continue;
                        inverseDistance = t3dFloatInvSqrt(dz * dz + dy * dy + dx * dx);
                        d = inverseDistance * inverseDistance * inverseDistance * dot;
                        red += d * light->color.x;
                        green += d * light->color.y;
                        blue += d * light->color.z;
                    }
                }
                out->red.f = red;
                out->green.f = green;
                out->blue.f = blue;
            }
        }
    }
}
