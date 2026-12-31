/* 0x10015580 s3dDestroyDMRGBTrack: frees a track nothing uses; its definition has one user less. Gives 0, or -49858 while the track is
   still used. The DLL exports the same code as s3dDestroyDMTrack too. */
#include "Dmsprite.h"

int __cdecl s3dDestroyDMRGBTrack(T3D_WORLD* world, DMRGBTrack* track)   /* 0x10015580 */
{
    int result;

    if (track->shareCount)
        return -49858;
    t3dUnshareObject(track->definition);
    if (track->flags & 1)
        t3dRemoveEntryFromDictionary(world, track->tag);
    result = _t3dRemoveItemFromList(world, track);
    if (track->tag)
        t3dFreeMemory(track->tag);
    t3dFreeMemory(track);
    return result;
}
