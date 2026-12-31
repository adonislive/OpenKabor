#include <stdlib.h>
#include "rdplib.h"

// 0x10034830 fast_malloc_init (the Mac client's name) -- sets up the store of message buffers: pools with blocks of 0x48, 0x90, 0x120 and 0x248 bytes,
// and a first piece of memory, at least bytes long, all for the last pool. Mistake of the DLL: malloc's result isn't tested
void __cdecl fast_malloc_init(unsigned int bytes)
{
    g_fast_malloc_ready = bytes;   // 0x102a5cdc
    list_init(&g_malloc_memory, 0, 0, 0);   // 0x102a6b20
    unsigned int size = 0x248;
    fast_malloc_pool_t* pool = &g_fast_malloc_pool[4];   // 0x102a6a20
    do {
        pool--;
        list_init(&pool->list, 0, 0, 0);
        InitializeCriticalSection(&pool->lock);
        pool->raw_size = size;
        pool->avail_size = (size - sizeof(fast_malloc_block_header_t)) & 0xfffffff8;
        size = (size >> 1) & 0x7ffffff8;
    } while (&pool->lock != &g_fast_malloc_pool[0].lock);   // 0x102a6a20
    unsigned int totalSize = ((bytes % 0x248 != 0) + bytes / 0x248) * 0x248;   // up to whole blocks of the last pool
    char* chunk = (char*)malloc(totalSize + sizeof(rdp_link_t));
    list_add_tail(&g_malloc_memory, chunk);   // 0x102a6b20
    char* base = chunk + sizeof(rdp_link_t);
    for (unsigned int i = 0; i < totalSize; i += 0x248) {
        list_add_tail(&g_fast_malloc_pool[3].list, base + i);   // 0x102a6a20
        g_fast_malloc_pool[3].chunks++;   // 0x102a6a20
    }
    unsigned int sum = 0;   // worked out and never used
    fast_malloc_pool_t* eachPool = g_fast_malloc_pool;   // 0x102a6a20
    do {
        sum = (sum >> 1) + eachPool->chunks;
        eachPool++;
    } while (&eachPool->chunks < &g_fast_malloc_pool[4].chunks);   // 0x102a6a20
}
