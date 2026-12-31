/* 0x1002fc00 _t3dParseBinaryDMRGBTrackInst: fragment type 0x33, a color track. Gives the track from s3dCreateDMRGBTrack 0x10015470, 0 when that gives
   none. */
#include "WorldFile.h"

typedef struct BinaryDMRGBTrackInst {
    int tag;
    int definition;                     /* 0x04 */
} BinaryDMRGBTrackInst;

T3D_OBJECT* __cdecl s3dCreateDMRGBTrack(T3D_WORLD* world, void* definition, int cycles, float speed);   /* 0x10015470 */

T3D_OBJECT* __cdecl _t3dParseBinaryDMRGBTrackInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002fc00 */
{
    BinaryDMRGBTrackInst* fragment = (BinaryDMRGBTrackInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* track = s3dCreateDMRGBTrack(file->world, definition, -1, 1.0f);   /* -1: without end */

    if (track) {
        setFragmentTag(file, track, fragment->tag);
        if (file->loadFlags)
            track->flags |= 0x10;
    }
    return track;
}
