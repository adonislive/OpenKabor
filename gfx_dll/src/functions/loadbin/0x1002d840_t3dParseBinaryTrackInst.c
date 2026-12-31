/* 0x1002d840 _t3dParseBinaryTrackInst: fragment type 0x13, a track. Gives the track from t3dCreateTrack 0x100243b0, 0 when that gives none, and 1 for
   one that the model can do without (_t3dTrackIsSkipped 0x1002d0e0): it is not made. */
#include "WorldFile.h"

typedef struct BinaryTrackInst {
    int tag;
    int definition;                     /* 0x04 */
    unsigned int flags;                 /* 0x08: 1: updateInterval is there, 2: backwards, 4: interpolate */
    int updateInterval;                 /* 0x0C */
} BinaryTrackInst;

int __cdecl _t3dTrackIsSkipped(T3D_BINARYLOADCONTEXT* file, int tag);             /* 0x1002d0e0 */
unsigned int __cdecl s3dCalcTrackAllocSize(const char* tag);   /* 0x10024390 */
void* __cdecl s3dAllocateMemoryFromPool(T3D_WORLD* world, unsigned int size, int kind);   /* 0x1001fcf0 */
T3D_OBJECT* __cdecl t3dCreateTrack(T3D_WORLD* world, void* memory, const char* tag, void* definition);   /* 0x100243b0 */
int __cdecl t3dSetTrackDefaultUpdateInterval(T3D_OBJECT* track, int interval);   /* 0x10019df0 */
int __cdecl t3dSetTrackDefaultSpeed(T3D_OBJECT* track, float speed);   /* 0x10024b10 */
int __cdecl t3dSetTrackDefaultReverse(T3D_OBJECT* track, int reverse);   /* 0x10024a50 */
int __cdecl t3dSetTrackDefaultInterpolate(T3D_OBJECT* track, int interpolate);   /* 0x10024a90 */

T3D_OBJECT* __cdecl _t3dParseBinaryTrackInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002d840 */
{
    BinaryTrackInst* fragment = (BinaryTrackInst*)file->fragment;
    const char* tag = 0;
    void* memory;
    void* definition;
    T3D_OBJECT* track;

    if (fragment->tag) {
        tag = getFragmentTag(file, fragment->tag);
        if (_t3dTrackIsSkipped(file, fragment->tag))
            return (T3D_OBJECT*)1;
    }
    memory = s3dAllocateMemoryFromPool(file->world, s3dCalcTrackAllocSize(tag), file->loadFlags);
    if (memory) {
        definition = getReference(file, fragment->definition);
        track = t3dCreateTrack(file->world, memory, tag, definition);
        if (track) {
            if (fragment->flags & 1)
                t3dSetTrackDefaultUpdateInterval(track, fragment->updateInterval);
            t3dSetTrackDefaultSpeed(track, 1.0f);
            t3dSetTrackDefaultReverse(track, (fragment->flags >> 1) & 1);
            t3dSetTrackDefaultInterpolate(track, (fragment->flags >> 2) & 1);
            if (file->loadFlags)
                track->flags |= 0x10;
        }
        return track;
    }
    return 0;
}
