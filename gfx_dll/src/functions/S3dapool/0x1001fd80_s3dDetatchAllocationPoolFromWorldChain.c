/* 0x1001fd80 s3dDetatchAllocationPoolFromWorldChain (named as in the PPC client, removeAllocationPoolFromList here before): takes a pool
   out of the world's chain of pools with room left; nothing happens when it is not in it. When it was the first one, the next pool's
   `previous` still points to it; that does no harm, because nothing follows `previous` of the first pool. */
#include "S3dapool.h"

void __cdecl s3dDetatchAllocationPoolFromWorldChain(T3D_WORLD* world, S3D_ALLOCATIONPOOL* pool)   /* 0x1001fd80 */
{
    if (!pool->next && !pool->previous) {
        if (pool->kind == 1) {
            if (pool != world->availablePoolsKind1)
                return;
        } else {
            if (pool != world->availablePools)
                return;
        }
    }
    if (pool->kind == 1) {
        if (pool == world->availablePoolsKind1)
            world->availablePoolsKind1 = pool->next;
        else {
            if (pool->previous)
                pool->previous->next = pool->next;
            if (pool->next)
                pool->next->previous = pool->previous;
        }
    } else {
        if (pool == world->availablePools)
            world->availablePools = pool->next;
        else {
            if (pool->previous)
                pool->previous->next = pool->next;
            if (pool->next)
                pool->next->previous = pool->previous;
        }
    }
    pool->next = 0;
    pool->previous = 0;
}
