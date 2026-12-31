/* 0x1004e9c0 s3dUpdateRegionLightSourceAnimations (named as in the PPC client, updateAnimationFrames here before): for each of the
   render context's lights (point or directional), moves its light on to the frame it should show at the context's time: a light whose
   definition has one frame or none shows frame 0; one that is suspended (flag 8), or whose next frame is not yet due, is left; else it moves on
   one frame for each frame's length that has passed (all at once when more than 16 have), going round to frame 0 at the end, and its
   next frame is due one frame's length after the last step. The light's skipFrames is not looked at; t3dDeferPolygon 0x10066740 goes on by
   one frame only when it is 0. The DLL's own mistake: with an update interval of 0 it divides by 0, which ends the game. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Lightapi.h"
}

extern "C" void s3dUpdateRegionLightSourceAnimations(T3D_RENDERCONTEXT* context)
{
    WorldLight** light;
    WorldLight** end;
    T3D_LIGHTINSTANCE* source;

    end = context->lights + context->lightCount;
    light = context->lights;
    for (; light < end; light++) {
        if ((*light)->type == 0x1e)
            source = ((T3D_POINTLIGHT*)*light)->light;
        else if ((*light)->type == 0x1f)
            source = ((DirectionalLight*)*light)->light;
        else
            continue;
        if (source) {
            if (source->definition) {
                if (source->definition->numFrames > 1) {
                    if (source->nextUpdateTime < context->time && !(source->flags & 8)) {
                        unsigned int delay = source->updateInterval;
                        unsigned int late = context->time - source->nextUpdateTime;

                        if (late > delay * 16) {
                            unsigned int steps = late / delay;

                            source->currentFrame += steps + 1;
                            source->currentFrame %= source->definition->numFrames;
                            late -= steps * delay;
                        } else {
                            while (late > delay) {
                                source->currentFrame++;
                                if (source->currentFrame >= source->definition->numFrames)
                                    source->currentFrame = 0;
                                late -= delay;
                            }
                            source->currentFrame++;
                            if (source->currentFrame >= source->definition->numFrames)
                                source->currentFrame = 0;
                        }
                        delay -= late;
                        if (delay >= 0)                     /* always: delay is unsigned; without the test the registers differ */
                            delay += context->time;
                        source->nextUpdateTime = delay;
                    }
                } else
                    source->currentFrame = 0;
            } else
                source->currentFrame = 0;
        }
    }
}
