/* 0x100508d0 s3dUpdateMaterialPaletteAnimations (named as in the Mac and PPC clients, updateMeshAnimations here before): once for each
   new time of the render context, moves a material palette's materials on. A material whose render method draws a texture and whose
   simple sprite has more than one frame goes on to the next frame when that is due, unless it is suspended (flag 8); with skipFrames it
   catches up on every frame it missed (in one step when more than 16 are). A material whose texture moves has its u and v moved on by the
   time that went by, kept between -1 and 1. The palette's animated then says whether it has anything that moves; once it is 0, the
   palette is only given the time. The DLL's own mistake: with skipFrames and an update interval of 0 it divides by 0, which ends the game. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Materapi.h"
#include "Ssprite.h"
}

extern "C" void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context)
{
    MaterialDefinition* material;
    SimpleSprite* sprite;
    SimpleSpriteDefinition* definition;
    unsigned int method;
    float time;
    unsigned int i;
    int changed;

    if (palette->lastUpdateTime == context->time)
        return;
    if (!palette->animated) {
        palette->lastUpdateTime = context->time;
        return;
    }
    time = (float)(context->time - palette->lastUpdateTime);
    palette->lastUpdateTime = context->time;
    changed = 0;
    for (i = 0; i < palette->numEntries; i++) {
        material = palette->entries[i];
        method = material->renderMethod;
        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        if (method & 0xFF00) {
            sprite = (SimpleSprite*)material->simpleSprite;
            definition = sprite->definition;
            if (definition && definition->numFrames > 1) {
                changed = 1;
                if (sprite->nextUpdateTime < context->time && !(sprite->flags & 8)) {
                    if (sprite->skipFrames) {
                        unsigned int delay = sprite->updateInterval;
                        unsigned int late = context->time - sprite->nextUpdateTime;

                        if (late > delay * 16) {
                            unsigned int steps = late / delay;

                            sprite->currentFrame += steps + 1;
                            sprite->currentFrame %= definition->numFrames;
                            late -= steps * delay;
                        } else {
                            while (late > delay) {
                                if (++sprite->currentFrame >= definition->numFrames)
                                    sprite->currentFrame = 0;
                                late -= delay;
                            }
                            if (++sprite->currentFrame >= definition->numFrames)
                                sprite->currentFrame = 0;
                        }
                        sprite->nextUpdateTime = context->time + delay - late;
                    } else {
                        if (++sprite->currentFrame >= definition->numFrames)
                            sprite->currentFrame = 0;
                        sprite->nextUpdateTime = sprite->updateInterval + context->time;
                    }
                    sprite->currentBMInfo = definition->bmInfoList[sprite->currentFrame];
                }
            }
        }
        if (material->uShiftPerMs != 0.0f) {
            changed = 1;
            material->uShift += time * material->uShiftPerMs;
            while (material->uShift > 1.0f)
                material->uShift -= 1.0f;
            while (material->uShift < -1.0f)
                material->uShift += 1.0f;
        }
        if (material->vShiftPerMs != 0.0f) {
            changed = 1;
            material->vShift += time * material->vShiftPerMs;
            while (material->vShift > 1.0f)
                material->vShift -= 1.0f;
            while (material->vShift < -1.0f)
                material->vShift += 1.0f;
        }
    }
    palette->animated = changed;
}
