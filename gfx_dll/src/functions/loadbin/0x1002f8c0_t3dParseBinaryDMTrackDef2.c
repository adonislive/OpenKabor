/* 0x1002f8c0 _t3dParseBinaryDMTrackDef2: fragment type 0x37, a deformation track's definition with packed points. Gives the definition from
   s3dDefineDMTrack2 0x10014e30, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryDMTrackDef2 {
    int tag;
    unsigned int flags;                 /* 0x04: by its place, as in the other fragments; not used here */
    unsigned short numPoints;           /* 0x08: how many a frame moves */
    unsigned short numFrames;           /* 0x0A */
    unsigned short updateInterval;      /* 0x0C */
    unsigned short firstFrame;          /* 0x0E */
    unsigned short scale;               /* 0x10: of the points; only kept (DMTrackData2 in Dmsprite.h) */
    short points[1];                    /* 0x12: packed */
} BinaryDMTrackDef2;

T3D_OBJECT* __cdecl s3dDefineDMTrack2(T3D_WORLD* world, int memory, const char* tag, unsigned short count, unsigned short frames,
    unsigned short first, unsigned short scale, unsigned int interval, short* list);   /* 0x10014e30 */

T3D_OBJECT* __cdecl _t3dParseBinaryDMTrackDef2(T3D_BINARYLOADCONTEXT* file)   /* 0x1002f8c0 */
{
    BinaryDMTrackDef2* fragment = (BinaryDMTrackDef2*)file->fragment;
    short* data = fragment->points;
    T3D_OBJECT* definition = s3dDefineDMTrack2(file->world, 0, getFragmentTag(file, fragment->tag), fragment->numPoints,
        fragment->numFrames, fragment->firstFrame, fragment->scale, fragment->updateInterval, data);

    if (definition && file->loadFlags)
        definition->flags |= 0x10;
    return definition;
}
