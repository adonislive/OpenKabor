/* 0x10024620 t3dGetTrackNumFrames: how many frames a track's definition has; 0 without a track. */
#include "Track.h"

unsigned int __cdecl t3dGetTrackNumFrames(T3D_TRACKINSTANCE* track)   /* 0x10024620 */
{
    if (track && track->definition) {
        if (track->definition->frames)
            return track->definition->frames->numFrames;
        if (track->definition->packedFrames)
            return track->definition->packedFrames->numFrames;
    }
    return 0;
}
