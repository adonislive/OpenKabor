/* 0x100249c0 t3dSetTrackDefaultToFrame: sets the frame a track goes to first. Gives 0, -49858 when there is no such frame. */
#include "Track.h"

int __cdecl t3dSetTrackDefaultToFrame(T3D_TRACKINSTANCE* track, unsigned int frame)   /* 0x100249c0 */
{
    if (frame >= (track->definition->frames ? track->definition->frames->numFrames : track->definition->packedFrames->numFrames))
        return -49858;
    track->timing.toFrame = (unsigned short)frame;
    return 0;
}
