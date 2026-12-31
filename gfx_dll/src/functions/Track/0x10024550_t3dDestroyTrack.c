/* 0x10024550 t3dDestroyTrack: frees a track when nothing uses it; its definition has one user less. Gives 0, or -49851 while it is still used.
   The DLL's own mistake: it frees the tag by itself, but t3dCreateTrack 0x100243b0 puts it behind the track in the same block. For a
   track with a tag and memory of its own, that damages the program's memory. The DLL makes no such track: the readers of world files
   give the memory (flag 0x20: nothing is freed) or no tag. */
#include "Track.h"

void __cdecl t3dFreeMemory(void* memory);                                       /* 0x100813a0 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);    /* 0x10012860 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);               /* 0x1001bc40 */

int __cdecl t3dDestroyTrack(T3D_WORLD* world, T3D_TRACKINSTANCE* track)   /* 0x10024550 */
{
    int result;

    if (track->shareCount)
        return -49851;
    track->definition->shareCount--;
    if (track->flags & 1)
        t3dRemoveEntryFromDictionary(world, track->tag);
    result = _t3dRemoveItemFromList(world, track);
    if (!(track->flags & 0x20)) {
        if (track->tag)
            t3dFreeMemory(track->tag);
        t3dFreeMemory(track);
    }
    return result;
}
