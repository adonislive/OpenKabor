#include <stdlib.h>  // malloc (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x00561220 fast_malloc_raw
// __cdecl pool allocator, recurses, uses EnterCriticalSection/LeaveCriticalSection.
// Pool stride 0x38. 4 pools. Last pool (3) allocates from system via malloc.

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

// list_remove_head 0x00561e10 (rdplib.h)
// list_add_head 0x00561d90 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)

#pragma optimize("t", on)
// 0x00561220
char* __cdecl fast_malloc_raw(unsigned int poolIndex)
{
    fast_malloc_pool_t* pool = &g_fast_malloc_pool[poolIndex];
    umutex_t* poolLock = &pool->lock;   // 0x0080afe0 for pool 0
    EnterCriticalSection(poolLock);
    list_t* freelist = &pool->list;   // 0x0080afcc for pool 0
    int item = (int)list_remove_head(freelist);   // 0x00561e10
    if (item == 0) {
        if (poolIndex + 1 == 4) {
            unsigned int size = pool->raw_size;
            unsigned int rounded = ((size % 0x248 != 0) + size / 0x248) * 0x248;
            rdp_link_t* chunk = (rdp_link_t*)malloc(rounded + 0x10);  // 0x005c8414
            chunk->item = chunk;
            list_add_tail(&g_malloc_memory, chunk);   // 0x00561dd0
            int* ptr = (int*)((char*)chunk + 0x10);
            if (rounded > 0) {
                unsigned int n = (rounded + 0x247) / 0x248;
                do {
                    ((rdp_link_t*)ptr)->item = ptr;
                    list_add_tail(&g_fast_malloc_pool[3].list, (rdp_link_t*)ptr);   // 0x00561dd0; 0x0080b074
                    ++g_fast_malloc_pool[3].chunks;   // 0x0080b070
                    ptr = (int*)((char*)ptr + 0x248);
                    --n;
                } while (n != 0);
            }
            unsigned int sum = 0;
            fast_malloc_pool_t* p = g_fast_malloc_pool;   // the old walk: the chunks counts from 0x80afc8 (0x0080afc8) to 0x80b0a8
            do {
                sum = sum / 2 + p->chunks;
                p++;
            } while (&p->chunks < &g_fast_malloc_pool[4].chunks);
            item = (int)list_remove_head(freelist);   // 0x00561e10
        } else {
            item = (int)fast_malloc_raw(poolIndex + 1);   // 0x00561220
            fast_malloc_pool_t* next = &g_fast_malloc_pool[poolIndex + 1];
            EnterCriticalSection(&next->lock);   // 0x0080b018 for pool 0
            --next->chunks;   // 0x0080b000 for pool 0
            LeaveCriticalSection(&next->lock);
            pool->chunks += 2;   // 0x0080afc8 for pool 0
            rdp_link_t* split = (rdp_link_t*)(pool->raw_size + item);
            split->item = split;
            list_add_head(freelist, split);   // 0x00561d90
        }
    }
    LeaveCriticalSection(poolLock);
    return (char*)item;
}
#pragma optimize("", on)
