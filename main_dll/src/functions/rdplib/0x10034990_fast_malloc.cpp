#include <stdlib.h>
#include "rdplib.h"

// 0x10034990 fast_malloc (the Mac client's name) -- returns a block for size bytes from the pool whose blocks are just large enough, or from malloc above
// 0x240; only then can it return 0, because fast_malloc_raw doesn't test what malloc returns
void* __cdecl fast_malloc(unsigned int size)
{
    unsigned int poolIndex;
    fast_malloc_block_header_t* block;
    for (poolIndex = 0; poolIndex < 4; poolIndex++) {
        if (size <= g_fast_malloc_pool[poolIndex].avail_size) {   // 0x102a6a20
            block = (fast_malloc_block_header_t*)fast_malloc_raw(poolIndex);
            break;
        }
    }
    if (poolIndex == 4)   // too large for the pools
        block = (fast_malloc_block_header_t*)malloc(size + sizeof(fast_malloc_block_header_t));
    if (block != 0) {
        block->pool = poolIndex;
        if (poolIndex == 4) block->size = size;
        else block->size = g_fast_malloc_pool[poolIndex].avail_size;   // 0x102a6a20
        block++;
    }
    return block;
}
