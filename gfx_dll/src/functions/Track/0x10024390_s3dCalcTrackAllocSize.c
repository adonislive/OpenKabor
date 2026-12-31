/* 0x10024390 s3dCalcTrackAllocSize: how many bytes t3dCreateTrack 0x100243b0 needs for a track and its tag. */
#include <string.h>
#include "Track.h"

unsigned int __cdecl s3dCalcTrackAllocSize(const char* tag)   /* 0x10024390 */
{
    unsigned int size;

    size = sizeof(T3D_TRACKINSTANCE);
    if (tag)
        size += strlen(tag) + 1;
    return size;
}
