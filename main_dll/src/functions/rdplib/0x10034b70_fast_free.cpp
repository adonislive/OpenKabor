#include <stdlib.h>
#include "rdplib.h"

// 0x10034b70 fast_free (the Mac client's name) -- puts a block back into its pool, or frees it when it came from malloc. ptr can't be 0
void __cdecl fast_free(void* ptr)
{
    fast_malloc_block_header_t* block = (fast_malloc_block_header_t*)ptr - 1;
    int poolIndex = block->pool;
    if (poolIndex == 4) {   // it came from malloc
        free(block);
        return;
    }
    umutex_t* poolLock = &g_fast_malloc_pool[poolIndex].lock;   // 0x102a6a20
    list_t* freelist = &g_fast_malloc_pool[poolIndex].list;   // 0x102a6a20
    EnterCriticalSection(poolLock);
    list_add_head(freelist, block);
    LeaveCriticalSection(poolLock);
}
