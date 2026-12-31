#include <stdlib.h>  // malloc (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x00561030 fast_malloc_init


extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

// list_init 0x00561d50 (rdplib.h)
// list_create 0x00561d70 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)

#pragma optimize("t", on)
// 0x00561030
void __cdecl fast_malloc_init(unsigned int requestedSize)
{
    g_fast_malloc_ready = (int)requestedSize;
    list_init(&g_malloc_memory);   // 0x00561d50
    list_create(&g_malloc_memory, 0, 0);   // 0x00561d70

    unsigned int size = 0x248;
    fast_malloc_pool_t* pool = &g_fast_malloc_pool[4];   // one past the last pool (0x0080b0a0; the old walk began at its list, 0x80b0ac)
    do {
        pool--;
        list_init(&pool->list);   // 0x00561d50
        list_create(&pool->list, 0, 0);   // 0x00561d70
        InitializeCriticalSection(&pool->lock);
        pool->raw_size = size;
        pool->avail_size = (size - 8) & 0xfffffff8;
        size = (size >> 1) & 0x7ffffff8;
    } while (&pool->list != &g_fast_malloc_pool[0].list);   // 0x80afcc

    unsigned int totalSize = ((requestedSize % 0x248 != 0) + requestedSize / 0x248) * 0x248;
    rdp_link_t* chunk = (rdp_link_t*)malloc((int)(totalSize + 0x10));  // 0x005c8414
    chunk->item = chunk;
    list_add_tail(&g_malloc_memory, chunk);   // 0x00561dd0
    int block = (int)chunk + 0x10;
    if (totalSize > 0) {
        unsigned int count = (totalSize + 0x247) / 0x248;
        do {
            ((rdp_link_t*)block)->item = (void*)block;
            list_add_tail(&g_fast_malloc_pool[3].list, (rdp_link_t*)(block));   // 0x00561dd0; 0x0080b074
            g_fast_malloc_pool[3].chunks = g_fast_malloc_pool[3].chunks + 1;   // 0x0080b070
            block = block + 0x248;
            count = count - 1;
        } while (count != 0);
    }

    unsigned int sum = 0;
    fast_malloc_pool_t* p = g_fast_malloc_pool;   // the old walk: the chunks counts from 0x80afc8 to 0x80b0a8
    do {
        sum = (sum >> 1) + p->chunks;
        p++;
    } while (&p->chunks < &g_fast_malloc_pool[4].chunks);
}
