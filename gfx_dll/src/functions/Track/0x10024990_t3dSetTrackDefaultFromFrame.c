/* 0x10024990 t3dSetTrackDefaultFromFrame: sets the frame a track starts with. Gives 0, -49858 when there is no such frame. */
#include "Track.h"

int __cdecl t3dSetTrackDefaultFromFrame(T3D_TRACKINSTANCE* track, unsigned int frame)   /* 0x10024990 */
{
    if (frame >= (track->definition->frames ? track->definition->frames->numFrames : track->definition->packedFrames->numFrames))
        return -49858;
    track->timing.fromFrame = (unsigned short)frame;
    return 0;
}
