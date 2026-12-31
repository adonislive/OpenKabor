/* 0x1002f810 _t3dParseBinaryDMTrackDef: fragment type 0x2E, a deformation track's definition. No file of the game has one; they have the
   second form (_t3dParseBinaryDMTrackDef2 0x1002f8c0). Gives the definition from s3dDefineDMTrack 0x10014c20, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryDMTrackDef {
    int tag;
    unsigned int flags;                 /* 0x04: by its place, as in the other fragments; not used here */
    unsigned int numPoints;             /* 0x08: how many a frame moves */
    unsigned int numFrames;             /* 0x0C */
    int updateInterval;                 /* 0x10 */
    int firstFrame;                     /* 0x14 */
    T3D_XYZ points[1];                  /* 0x18 */
} BinaryDMTrackDef;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
T3D_OBJECT* __cdecl s3dDefineDMTrack(T3D_WORLD* world, const char* tag, unsigned int count, unsigned int frames, int first, unsigned int interval,
                                          T3D_XYZ** list);   /* 0x10014c20 */

T3D_OBJECT* __cdecl _t3dParseBinaryDMTrackDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002f810 */
{
    BinaryDMTrackDef* fragment = (BinaryDMTrackDef*)file->fragment;
    T3D_XYZ* data = fragment->points;
    T3D_XYZ** frames = 0;
    T3D_OBJECT* definition;
    unsigned int i;

    if (fragment->numFrames > 0) {
        frames = (T3D_XYZ**)t3dAllocateMemory(fragment->numFrames * sizeof(*frames));
        if (!frames)
            return 0;
        for (i = 0; i < fragment->numFrames; i++) {
            frames[i] = data;
            data += fragment->numPoints;
        }
    }
    definition = s3dDefineDMTrack(file->world, getFragmentTag(file, fragment->tag), fragment->numPoints, fragment->numFrames,
                                  fragment->firstFrame, fragment->updateInterval, frames);
    if (definition && file->loadFlags)
        definition->flags |= 0x10;
    if (fragment->numFrames > 0)
        t3dFreeMemory(frames);
    return definition;
}
