/* 0x1002cee0 _t3dParseBinaryTrackDef: fragment type 0x12, a track's definition, its frames packed (flag 8) or not. Gives the definition from
   _t3dDefineTrack2 0x10023fd0 or _t3dDefineTrack 0x10023d60, 0 when that gives none, and 1 for one that the model can do without (_t3dTrackIsSkipped
   0x1002d0e0): it is not made. In a file with "_chr" in its name packed tracks of more than 11 frames go without g_unSkipFrames frames after
   each one they keep. */
#include <string.h>
#include "WorldFile.h"
#include "Track.h"

typedef struct BinaryTrackDef {
    int tag;
    unsigned int flags;                 /* 0x04: 8: the frames are packed */
    unsigned int numFrames;             /* 0x08 */
    float frames[1];                    /* 0x0C: packed ones are S3D_PFRAMETRANSFORMs (Track.h) */
} BinaryTrackDef;

extern unsigned int g_unSkipFrames;       /* how many frames to leave out after each one, for "_chr" files */   /* 0x102089bc */
extern int t3dgn_NumObseleteObjects;                /* objects in the older forms of the files, for s3dGetNumObsoleteObjects 0x10030170 */   /* 0x102089c8 */

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
int __cdecl _t3dTrackIsSkipped(T3D_BINARYLOADCONTEXT* file, int tag);             /* 0x1002d0e0 */
T3D_TRACKDEFINITION* __cdecl _t3dDefineTrack(T3D_WORLD* world, const char* tag, unsigned int count, T3D_FRAMETRANSFORM* frames); /* 0x10023d60 */
unsigned int __cdecl s3dCalcTrackDef2AllocSize(const char* tag, unsigned int count);   /* 0x10023fa0 */
void* __cdecl s3dAllocateMemoryFromPool(T3D_WORLD* world, unsigned int size, int kind);   /* 0x1001fcf0 */
T3D_TRACKDEFINITION* __cdecl _t3dDefineTrack2(T3D_WORLD* world, void* memory, const char* tag, unsigned int count,
                                                        unsigned int skip, S3D_PFRAMETRANSFORM* frames);   /* 0x10023fd0 */

static __inline int definePackedTrack(T3D_BINARYLOADCONTEXT* file, BinaryTrackDef* fragment, unsigned int count, unsigned int skip,
                                          T3D_TRACKDEFINITION** at)
{
    void* memory;

    memory = s3dAllocateMemoryFromPool(file->world, s3dCalcTrackDef2AllocSize(getFragmentTag(file, fragment->tag), count),
                                       file->loadFlags);
    if (!memory)
        return 0;
    *at = _t3dDefineTrack2(file->world, memory, getFragmentTag(file, fragment->tag), fragment->numFrames,
                                       skip, (S3D_PFRAMETRANSFORM*)fragment->frames);
    return 1;
}

T3D_TRACKDEFINITION* __cdecl _t3dParseBinaryTrackDef(void* context)   /* 0x1002cee0 */
{
    T3D_FRAMETRANSFORM* frames = 0;
    T3D_BINARYLOADCONTEXT* file = (T3D_BINARYLOADCONTEXT*)context;
    BinaryTrackDef* fragment = (BinaryTrackDef*)file->fragment;
    unsigned int skip = 0;
    T3D_TRACKDEFINITION* definition;

    if (_t3dTrackIsSkipped(file, fragment->tag))
        return (T3D_TRACKDEFINITION*)1;
    if (!(fragment->flags & 8)) {
        unsigned int count;
        float* data;
        T3D_FRAMETRANSFORM* frame;
        T3D_FRAMETRANSFORM* end;

        t3dgn_NumObseleteObjects++;
        frames = (T3D_FRAMETRANSFORM*)t3dAllocateMemory(fragment->numFrames * sizeof(T3D_FRAMETRANSFORM));
        if (!frames)
            return 0;
        frame = frames;
        end = frames + fragment->numFrames;
        data = fragment->frames;
        for (; frame < end; frame++) {
            frame->scale = *data++;
            frame->position = *(T3D_XYZ*)data;
            data += 3;
            frame->rotation = *(T3D_QUATERNION*)data;
            data += 4;
        }
        count = fragment->numFrames;
        definition = _t3dDefineTrack(file->world, getFragmentTag(file, fragment->tag), count, frames);
    } else {
        unsigned int count = fragment->numFrames;

        if (strstr(file->name, "_chr") && g_unSkipFrames > 0 && count > 11) {
            count = (count - 2) / (g_unSkipFrames + 1) + 2;
            skip = g_unSkipFrames;
        }
        if (!definePackedTrack(file, fragment, count, skip, &definition))
            return 0;
    }
    if (!definition) {
        if (frames)
            t3dFreeMemory(frames);
    } else if (file->loadFlags) {
        if (definition->frames) {
            definition->flags |= 0x10;
            definition->frames->defaultInstance->flags |= 0x10;
        } else {
            definition->flags |= 0x10;
            definition->packedFrames->defaultInstance->flags |= 0x10;
        }
    }
    return definition;
}
