/* 0x100244d0 t3dDuplicateTrack: a copy of a track, without a tag. It goes on from the same frame; only its updateTime is set anew, as
   Track.h says. The 0 for no memory never comes: t3dAllocateMemory 0x10081140 ends the program instead. */
#include <windows.h>
#include "Track.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                             /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                       /* 0x100813a0 */
int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                    /* 0x1001b540 */

T3D_TRACKINSTANCE* __cdecl t3dDuplicateTrack(T3D_WORLD* world, T3D_TRACKINSTANCE* from)   /* 0x100244d0 */
{
    T3D_TRACKINSTANCE* track;

    track = (T3D_TRACKINSTANCE*)t3dAllocateMemory(sizeof(T3D_TRACKINSTANCE));
    if (!track) {
        OutputDebugStringA("CreateTrack: Allocation of instance failed\n");
        return 0;
    }
    *track = *from;
    track->tag = 0;
    track->flags = 0;
    track->shareCount = 0;
    track->timing.updateTime = track->timing.updateInterval + world->time;
    if (_t3dAddItemToList(world, track)) {
        OutputDebugStringA("CreateTrack: AddItemToList failed\n");
        t3dFreeMemory(track);
        return 0;
    }
    track->definition->shareCount++;
    return track;
}
