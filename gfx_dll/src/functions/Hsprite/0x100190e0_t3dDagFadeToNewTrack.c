/* 0x100190e0 t3dDagFadeToNewTrack: lets a part go over to another track in `duration` milliseconds from now. The new track starts at its
   first frame, the old one stands still. When the part is still fading to a track, it jumps to that one first. Gives 0, or -49858 when
   there is no new track or the part has none. */
#include "Hsprite.h"

int __cdecl t3dDagFadeToNewTrack(T3D_DAG* dag, T3D_TRACKINSTANCE* track, T3D_WORLD* world, unsigned int duration)   /* 0x100190e0 */
{
    unsigned int now;
    unsigned int frames;

    if (!track || !dag->track)
        return -49858;
    if (dag->pendingTrack) {
        dag->track = dag->pendingTrack;
        dag->timing = dag->pendingTiming;
    }
    dag->pendingTrack = track;
    dag->pendingTiming = track->timing;
    now = world->time;
    frames = t3dGetTrackNumFrames(track);
    dag->pendingTiming.fromFrame = 0;
    dag->pendingTiming.toFrame = 1;
    if (dag->pendingTiming.toFrame >= frames)
        dag->pendingTiming.toFrame = 0;
    dag->pendingTiming.interpolationValue = 0.0f;
    dag->pendingTiming.timeThisFrame = 0;
    dag->pendingTiming.numCycles = 0;
    dag->pendingTiming.updateTime = now;
    dag->fadeStartTime = world->time;
    dag->fadeDuration = duration;
    return 0;
}
