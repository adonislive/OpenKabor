// COMPILE_FLAGS: /O2
/* 0x10008440 s3dReallocateClipSegmentStack: makes room in the world's stack of clip segments, which the collision tests use on their way
   down the world's tree, for 100 more than it has regions. Gives 0, or -49858 when the stack can't grow because memory is short
   (t3dReallocateMemory 0x10081280); the memory of the old one is lost then: the DLL's own mistake. */
#include "World.h"
#include "Object.h"

int __cdecl s3dReallocateClipSegmentStack(T3D_WORLD* world)   /* 0x10008440 */
{
    int result = 0;
    unsigned int room = world->numRegions + 100;

    if (!world->clipSegmentStack || world->maxClipSegments < room) {
        if (!world->clipSegmentStack)
            world->clipSegmentStack = (ClipSegment*)t3dAllocateMemory(room * sizeof(ClipSegment));
        else
            world->clipSegmentStack = (ClipSegment*)t3dReallocateMemory(world->clipSegmentStack, room * sizeof(ClipSegment));
        if (!world->clipSegmentStack)
            result = -49858;
        else
            world->maxClipSegments = room;
    }
    return result;
}
