/* 0x10015060 s3dIsDMTrackValid: 0 for a DM track (type 0x4a), else -49858. It tests for a null pointer but reads the type all the same,
   so a null pointer crashes: the DLL's own mistake. */
#include "Dmsprite.h"

int __cdecl s3dIsDMTrackValid(DMTrack* track)   /* 0x10015060 */
{
    int result = 0;

    if (!track)
        result = -49858;
    if (track->type != 0x4a)
        result = -49858;
    return result;
}
