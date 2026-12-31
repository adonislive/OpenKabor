/* 0x10015660 _s3dUpdateDMTrackTimingInfo: moves a track's frame on to the time `now` and counts the cycles done. After its last cycle it is
   marked done and stays at the frame before its start frame (with a negative speed, at the one after it). Nothing happens to a track
   that is done or has fewer than two frames. A frame below 0, -n, becomes frame n: from start frame 0 a negative speed gives the frames
   in the same order as a positive one. With an update interval of 0 no steps are counted, so the track stays at its start frame: the
   division gives no number, and turned into a whole one (_ftol) that is 0. */
#include "Dmsprite.h"

void __cdecl _s3dUpdateDMTrackTimingInfo(S3D_DMTRACKTIMING* timing, unsigned int frames, unsigned int now)   /* 0x10015660 */
{
    int steps;
    int frame;

    if (timing->donePlaying)
        return;
    if (frames <= 1)
        return;
    if (timing->startTime > now)
        timing->startTime = now;
    steps = (int)((float)(now - timing->startTime) * timing->playSpeed / (double)timing->updateInterval);
    if (timing->numCyclesToPlay > 0 && steps >= timing->numCyclesToPlay * (int)frames) {
        timing->donePlaying = 1;
        frame = timing->startFrame - 1;
        if (frame < 0)
            frame += frames;
        timing->numCycles = timing->numCyclesToPlay;
    } else if (timing->numCyclesToPlay > 0 && steps <= -(timing->numCyclesToPlay * (int)frames)) {
        timing->donePlaying = 1;
        frame = timing->startFrame + 1;
        timing->numCycles = timing->numCyclesToPlay;
    } else {
        frame = timing->startFrame + steps;
        if (steps < 0)
            steps = -steps;
        timing->numCycles = steps / (int)frames;
    }
    if (frame < 0)
        frame = frames - frame;
    timing->currentFrame = frame % (int)frames;
}
