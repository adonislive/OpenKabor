/* 0x10024940 t3dIsTrackValid: 1 when this is a track with a definition, else 0. */
#include "Track.h"

int __cdecl t3dIsTrackValid(T3D_TRACKINSTANCE* track)   /* 0x10024940 */
{
    if (!track)
        return 0;
    if (!track->definition)
        return 0;
    if (track->definition->type != 0x15)
        return 0;
    return track->type == 0x16;
}
