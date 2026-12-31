/* 0x1001fc90 s3dDestroyAllocationPool: frees a pool, and with it everything that was given out of it, and takes it out of the world's lists;
   one with a tag in the dictionary (flag 1) leaves that too. Gives 0, or -49858 as long as shareCount is not 0; nothing in the DLL
   raises it. */
#include "S3dapool.h"

void __cdecl s3dDetatchAllocationPoolFromWorldChain(T3D_WORLD* world, S3D_ALLOCATIONPOOL* pool);    /* 0x1001fd80 */
int __cdecl t3dRemoveEntryFromDictionary(T3D_WORLD* world, const char* tag);                       /* 0x10012860 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                                  /* 0x1001bc40 */

int __cdecl s3dDestroyAllocationPool(T3D_WORLD* world, S3D_ALLOCATIONPOOL* pool)   /* 0x1001fc90 */
{
    int result;

    if (pool->shareCount)
        return -49858;
    s3dDetatchAllocationPoolFromWorldChain(world, pool);
    if (pool->flags & 1)
        t3dRemoveEntryFromDictionary(world, pool->tag);
    result = _t3dRemoveItemFromList(world, pool);
    if (pool->tag)
        t3dFreeMemory(pool->tag);
    t3dFreeMemory(pool);
    return result;
}
