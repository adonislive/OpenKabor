/* 0x1002f920 _t3dParseBinaryDMTrackInst: fragment type 0x2F, a deformation track. Gives the track from s3dCreateDMTrack 0x10015080, 0 when that gives
   none. */
#include "WorldFile.h"

typedef struct BinaryDMTrackInst {
    int tag;
    int definition;                     /* 0x04 */
} BinaryDMTrackInst;

T3D_OBJECT* __cdecl s3dCreateDMTrack(T3D_WORLD* world, void* definition, int cycles, float speed);   /* 0x10015080 */

T3D_OBJECT* __cdecl _t3dParseBinaryDMTrackInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002f920 */
{
    BinaryDMTrackInst* fragment = (BinaryDMTrackInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* track = s3dCreateDMTrack(file->world, definition, -1, 1.0f);      /* -1: without end */

    if (track) {
        setFragmentTag(file, track, fragment->tag);
        if (file->loadFlags)
            track->flags |= 0x10;
    }
    return track;
}
