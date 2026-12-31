/* 0x1001fcf0 s3dAllocateMemoryFromPool: gives `size` bytes, all 0, for an object of a world file: from the first pool of this kind (1: it
   stays when the world is emptied) with enough room, or from a new one of 1 MB (its header included), larger if size asks for it. A piece
   is never given back by itself, it goes with its pool. Sizes are not rounded up, so a piece can start at any address, an odd one too. A
   pool that is 98 % full leaves the chain of those with room. Gives 0 only for more than 100 MB. */
#include "S3dapool.h"

void __cdecl s3dDetatchAllocationPoolFromWorldChain(T3D_WORLD* world, S3D_ALLOCATIONPOOL* pool);      /* 0x1001fd80 */
S3D_ALLOCATIONPOOL* __cdecl s3dCreateAllocationPool(T3D_WORLD* world, unsigned int size, int kind);   /* 0x1001fbb0 */

void* __cdecl s3dAllocateMemoryFromPool(T3D_WORLD* world, unsigned int size, int kind)   /* 0x1001fcf0 */
{
    S3D_ALLOCATIONPOOL* next;
    S3D_ALLOCATIONPOOL* pool;
    char* memory;

    if (kind == 1)
        next = world->availablePoolsKind1;
    else
        next = world->availablePools;
    for (; next; next = next->next) {
        if (next->size - next->used >= size)
            break;
    }
    pool = next;
    if (!pool) {
        pool = s3dCreateAllocationPool(world, size < 0xfffd0 ? 0xfffd0 : size, kind);
        if (!pool)
            return 0;
    }
    memory = pool->memory + pool->used;
    pool->used += size;
    if (pool->used >= pool->fullSize)
        s3dDetatchAllocationPoolFromWorldChain(world, pool);
    return memory;
}
