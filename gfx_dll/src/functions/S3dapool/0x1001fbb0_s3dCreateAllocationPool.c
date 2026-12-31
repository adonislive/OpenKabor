/* 0x1001fbb0 s3dCreateAllocationPool: makes a pool with `size` bytes to give out, all 0, and puts it in the world's list and first in the
   chain of pools with room left. kind: the flags the world file is loaded with (t3dParseReadWorld). A pool of kind 1 stays when the world
   is emptied (flag 0x10, t3dFlushWorld), every other one goes. Gives the pool, or 0 for more than 100 MB (t3dAllocateMemory).
   The DLL's own mistake: the objects in the pool stay for any flags but 0, the pool only for 1. eqgame gives only 0 and 1; with another
   number the world would keep objects whose memory is freed. */
#include "S3dapool.h"

int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                   /* 0x1001b540 */

S3D_ALLOCATIONPOOL* __cdecl s3dCreateAllocationPool(T3D_WORLD* world, unsigned int size, int kind)   /* 0x1001fbb0 */
{
    S3D_ALLOCATIONPOOL* pool = (S3D_ALLOCATIONPOOL*)t3dAllocateMemory(size + sizeof(S3D_ALLOCATIONPOOL));

    if (pool) {
        pool->type = 0x53;
        pool->number = 0;
        pool->tag = 0;
        pool->flags = 0;
        pool->shareCount = 0;
        pool->size = size;
        pool->fullSize = (unsigned int)(size * 0.98f);
        pool->used = 0;
        pool->memory = (char*)(pool + 1);
        pool->kind = kind;
        pool->next = 0;
        pool->previous = 0;
        if (kind == 1)
            pool->flags = 0x10;
        if (_t3dAddItemToList(world, pool)) {
            t3dFreeMemory(pool);
            return 0;
        }
        if (pool->kind == 1) {
            pool->next = world->availablePoolsKind1;
            if (pool->next)
                pool->next->previous = pool;
            world->availablePoolsKind1 = pool;
        } else {
            pool->next = world->availablePools;
            if (pool->next)
                pool->next->previous = pool;
            world->availablePools = pool;
        }
        return pool;
    }
    return 0;
}
