/* 0x1004d3b0 s3dInitDMSpriteRGBPool2 (named as in the Mac and PPC clients, applyLightingToMesh here before): the start of each point's
   color in the render context, for a DM sprite whose definition was made by s3dDefineDMSprite: the sprite's constantAmbient plus the
   world's specialAmbient, and then
   - with the definition's own colors (when it has them and flag 0x200000 or bPrecalcLightingOn 0x100f63e8 is set): with the flag, each
     point's color plus its alpha times the context's ambient; else the context's ambient times ambientScale plus each color;
   - else with the colors of the RGB track's frame (flag 0x800000 on its definition, or bPrecalcLightingOn 0x100f63e8), the same way;
   - else the context's ambient times ambientScale plus the world's constantAmbient, the same for every point.
   Only the points the render context marks in view are written. */
/* The forms that decide the registers and the order of the instructions:
   - color is set inside each arm, after the test of the flag. The compiler lifts the two equal loads above the jump again.
   - Under the track, the arms read it through sprite->dmRGBTrack again, the tests through the local. The two reads of the
     track's definition are then not shared, so the track counts more uses than `definition`: it gets its register first and `definition`
     goes to the stack. With the local in the arms too, `definition` takes ebx; with sprite->dmRGBTrack in the tests too, the setup comes out wrong.
   - track is read after the three base sums. Read before them it is refused ebx and takes ebp.
   - The last branch adds the base in one statement and constantAmbient in a second. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "RenderFunctions.h"
}

extern "C" {
extern int bPrecalcLightingOn;                        /* 0x100f63e8: set: use the colors even without the flags */
}

extern "C" void s3dInitDMSpriteRGBPool2(S3D_DMSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world, float ambientScale)
{
    float ambientRed, ambientGreen, ambientBlue;
    float baseRed, baseGreen, baseBlue;
    float alpha;
    S3D_DMSPRITEDEFINITION* definition;
    DMRGBTrack* track;
    T3D_RGBUNION* out;
    T3D_RGBUNION* end;
    unsigned char* inView;
    T3D_RGB* color;

    ambientRed = context->ambientRed;
    ambientGreen = context->ambientGreen;
    ambientBlue = context->ambientBlue;
    baseRed = _t3dgGlobals.colorToFloat[sprite->constantAmbient.r];
    baseRed += _t3dgGlobals.colorToFloat[world->specialAmbient[2]];
    baseGreen = _t3dgGlobals.colorToFloat[sprite->constantAmbient.g];
    baseGreen += _t3dgGlobals.colorToFloat[world->specialAmbient[1]];
    baseBlue = _t3dgGlobals.colorToFloat[sprite->constantAmbient.b];
    baseBlue += _t3dgGlobals.colorToFloat[world->specialAmbient[0]];
    track = sprite->dmRGBTrack;
    definition = sprite->definition;
    out = context->colors;
    inView = context->pointsInView;
    end = out + definition->data->numVertices;
    if (definition->data->numRGBColors && (bPrecalcLightingOn || (definition->flags & 0x200000))) {   /* 0x100f63e8 */
        if (definition->flags & 0x200000) {
            color = (T3D_RGB*)definition->data->rgbColors;
            for (; out < end; out++, color++, inView++) {
                if (*inView) {
                    alpha = _t3dgGlobals.colorToFloat[color->a];
                    out->red.f = alpha * ambientRed + _t3dgGlobals.colorToFloat[color->r] + baseRed;
                    out->green.f = alpha * ambientGreen + _t3dgGlobals.colorToFloat[color->g] + baseGreen;
                    out->blue.f = alpha * ambientBlue + _t3dgGlobals.colorToFloat[color->b] + baseBlue;
                }
            }
        } else {
            color = (T3D_RGB*)definition->data->rgbColors;
            ambientRed = ambientRed * ambientScale + baseRed;
            ambientGreen = ambientGreen * ambientScale + baseGreen;
            ambientBlue = ambientBlue * ambientScale + baseBlue;
            for (; out < end; out++, color++, inView++) {
                if (*inView) {
                    out->red.f = ambientRed + _t3dgGlobals.colorToFloat[color->r];
                    out->green.f = ambientGreen + _t3dgGlobals.colorToFloat[color->g];
                    out->blue.f = ambientBlue + _t3dgGlobals.colorToFloat[color->b];
                }
            }
        }
        return;
    }
    if (track && (bPrecalcLightingOn || (track->definition->flags & 0x800000))) {   /* 0x100f63e8 */
        if (track->definition->flags & 0x800000) {
            color = (T3D_RGB*)sprite->dmRGBTrack->definition->frames[sprite->dmRGBTrack->timing.currentFrame];
            for (; out < end; out++, inView++, color++) {
                if (*inView) {
                    alpha = _t3dgGlobals.colorToFloat[color->a];
                    out->red.f = alpha * ambientRed + _t3dgGlobals.colorToFloat[color->r] + baseRed;
                    out->green.f = alpha * ambientGreen + _t3dgGlobals.colorToFloat[color->g] + baseGreen;
                    out->blue.f = alpha * ambientBlue + _t3dgGlobals.colorToFloat[color->b] + baseBlue;
                }
            }
        } else {
            color = (T3D_RGB*)sprite->dmRGBTrack->definition->frames[sprite->dmRGBTrack->timing.currentFrame];
            ambientRed = ambientRed * ambientScale + baseRed;
            ambientGreen = ambientGreen * ambientScale + baseGreen;
            ambientBlue = ambientBlue * ambientScale + baseBlue;
            for (; out < end; out++, inView++, color++) {
                if (*inView) {
                    out->red.f = ambientRed + _t3dgGlobals.colorToFloat[color->r];
                    out->green.f = ambientGreen + _t3dgGlobals.colorToFloat[color->g];
                    out->blue.f = ambientBlue + _t3dgGlobals.colorToFloat[color->b];
                }
            }
        }
        return;
    }
    ambientRed = ambientRed * ambientScale + baseRed;
    ambientRed += _t3dgGlobals.colorToFloat[world->constantAmbient[2]];
    ambientGreen = ambientGreen * ambientScale + baseGreen;
    ambientGreen += _t3dgGlobals.colorToFloat[world->constantAmbient[1]];
    ambientBlue = ambientBlue * ambientScale + baseBlue;
    ambientBlue += _t3dgGlobals.colorToFloat[world->constantAmbient[0]];
    for (; out < end; out++, inView++) {
        if (*inView) {
            out->red.f = ambientRed;
            out->green.f = ambientGreen;
            out->blue.f = ambientBlue;
        }
    }
}
