#include <stdlib.h>
#include "rdplib.h"

// 0x10034a00 fast_malloc_raw (the Mac client's name) -- takes a block, with its header, out of a pool. An empty pool gets one of the next larger pool
// in two halves; the last one gets new memory. Mistake of the DLL: malloc's result isn't tested there
char* __cdecl fast_malloc_raw(unsigned int poolIndex)
{
    fast_malloc_pool_t* pool = &g_fast_malloc_pool[poolIndex];   // 0x102a6a20
    umutex_t* poolLock = &pool->lock;
    EnterCriticalSection(poolLock);
    list_t* freelist = &pool->list;
    char* block = (char*)list_remove_head(freelist);
    if (block == 0) {
        if (poolIndex + 1 == 4) {   // the last pool
            unsigned int size = pool->raw_size;
            unsigned int rounded = ((size % 0x248 != 0) + size / 0x248) * 0x248;   // up to whole blocks of this pool
            char* chunk = (char*)malloc(rounded + sizeof(rdp_link_t));
            list_add_tail(&g_malloc_memory, chunk);   // 0x102a6b20
            char* base = chunk + sizeof(rdp_link_t);
            for (unsigned int i = 0; i < rounded; i += 0x248) {
                list_add_tail(&g_fast_malloc_pool[3].list, base + i);   // 0x102a6a20
                ++g_fast_malloc_pool[3].chunks;   // 0x102a6a20
            }
            unsigned int sum = 0;   // worked out and never used
            fast_malloc_pool_t* eachPool = g_fast_malloc_pool;   // 0x102a6a20
            do {
                sum = sum / 2 + eachPool->chunks;
                eachPool++;
            } while (&eachPool->chunks < &g_fast_malloc_pool[4].chunks);   // 0x102a6a20
            block = (char*)list_remove_head(freelist);
        } else {
            block = fast_malloc_raw(poolIndex + 1);
            fast_malloc_pool_t* next = &g_fast_malloc_pool[poolIndex + 1];   // 0x102a6a20
            EnterCriticalSection(&next->lock);
            --next->chunks;
            LeaveCriticalSection(&next->lock);
            pool->chunks += 2;
            // raw_size is read through the array, not through pool: so the += 2 is stored first
            list_add_head(freelist, g_fast_malloc_pool[poolIndex].raw_size + block);   // 0x102a6a20
        }
    }
    LeaveCriticalSection(poolLock);
    return block;
}
