/* 0x10024b20 _t3dUpdateTrackFrame: moves a timing on to the time now, over the frames of the track's definition. One that plays once
   (oneCycle) stays on the last frame. With an updateInterval of 0 only its updateTime changes. A speed below 0 counts here as the same
   speed above 0: this function never plays backwards. */
#include "Track.h"

void __cdecl _t3dUpdateTrackFrame(T3D_TRACKINSTANCE* track, T3D_TRACKTIMING* timing, unsigned int now)   /* 0x10024b20 */
{
    unsigned int count = track->definition->frames ? track->definition->frames->numFrames : track->definition->packedFrames->numFrames;
    int time;

    if (count) {
        int period = timing->updateInterval;
        float elapsed;
        int frames;

        if (period <= 0) {
            timing->updateTime = now;
            return;
        }
        time = timing->timeThisFrame;
        elapsed = now - timing->updateTime;
        if (timing->speed > 0.0f)
            time += (int)(elapsed * timing->speed);
        else
            time -= (int)(elapsed * timing->speed);
        if (time > period) {
            frames = time / period;
            time %= period;
            timing->fromFrame += frames;
            if (!timing->oneCycle)
                timing->numCycles += timing->fromFrame / count;
            else if (timing->fromFrame >= count - 1)
                timing->numCycles++;
            timing->fromFrame %= count;
            if (timing->interpolate) {
                timing->toFrame = timing->fromFrame + 1;
                if (timing->toFrame >= count)
                    timing->toFrame = 0;
                timing->interpolationValue = (float)time / period;
            } else {
                timing->toFrame = timing->fromFrame;
            }
        } else if (timing->interpolate) {
            timing->interpolationValue = (float)time / period;
        }
        timing->timeThisFrame = time;
    } else {
        timing->fromFrame = 0;
        timing->toFrame = 0;
        timing->interpolationValue = 0.0f;
        timing->timeThisFrame = 0;
    }
    if (timing->oneCycle && timing->numCycles >= 1) {
        timing->fromFrame = count - 1;
        timing->toFrame = count - 1;
        timing->interpolationValue = 0.0f;
        timing->timeThisFrame = time;
    }
    timing->updateTime = now;
}
