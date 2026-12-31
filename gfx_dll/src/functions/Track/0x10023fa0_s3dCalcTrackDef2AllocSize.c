/* 0x10023fa0 s3dCalcTrackDef2AllocSize: how many bytes _t3dDefineTrack2 0x10023fd0 needs for a definition with packed
   frames, its default instance and its tag. */
#include <string.h>
#include "Track.h"

unsigned int __cdecl s3dCalcTrackDef2AllocSize(const char* tag, unsigned int count)   /* 0x10023fa0 */
{
    unsigned int size;

    size = sizeof(T3D_TRACKDEFINITION) + sizeof(PackedTrackFrames) + count * sizeof(S3D_PFRAMETRANSFORM) + sizeof(T3D_TRACKINSTANCE);
    if (tag)
        size += strlen(tag) + 1;
    return size;
}
