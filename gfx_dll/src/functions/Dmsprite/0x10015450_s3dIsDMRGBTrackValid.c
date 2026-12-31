/* 0x10015450 s3dIsDMRGBTrackValid: 0 for a DM RGB track (type 0x4f), else -49858. It tests for a null pointer but reads the type all the
   same, so a null pointer crashes: the DLL's own mistake. */
#include "Dmsprite.h"

int __cdecl s3dIsDMRGBTrackValid(DMRGBTrack* track)   /* 0x10015450 */
{
    int result = 0;

    if (!track)
        result = -49858;
    if (track->type != 0x4f)
        result = -49858;
    return result;
}
