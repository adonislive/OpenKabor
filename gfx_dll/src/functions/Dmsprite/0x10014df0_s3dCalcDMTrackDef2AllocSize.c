/* 0x10014df0 s3dCalcDMTrackDef2AllocSize: how many bytes s3dDefineDMTrack2 needs. */
#include "Dmsprite.h"

unsigned int __cdecl s3dCalcDMTrackDef2AllocSize(const char* tag, unsigned short count, unsigned short frames)   /* 0x10014df0 */
{
    unsigned int size = count * frames * 6 + sizeof(DMTrackDefinition) + sizeof(DMTrackData2);

    if (tag)
        size += strlen(tag) + 1;
    return size;
}
