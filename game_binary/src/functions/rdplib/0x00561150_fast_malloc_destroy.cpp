
// 0x00561150 fast_malloc_destroy

#include <stdlib.h>  // free (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// list_remove_head 0x00561e10 (rdplib.h)

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);  // 0x005e3104 DeleteCriticalSection IAT entry

typedef void (__stdcall *DELETECSFN)(void*);

#pragma optimize("t", on)
// 0x00561150
void __cdecl fast_malloc_destroy()
{
    unsigned int total = 0;
    void* item = list_remove_head(&g_malloc_memory);   // 0x00561e10
    while (item) {
        free(item);  // 0x005c7bed
        item = list_remove_head(&g_malloc_memory);   // 0x00561e10
    }

    DELETECSFN pDeleteCS = DeleteCriticalSection; // 0x005e3104
    fast_malloc_pool_t* pool = g_fast_malloc_pool;   // the walk runs over the locks from 0x0080afe0 to 0x0080b0c0
    do {
        total = total / 2 + pool->chunks;
        pDeleteCS(&pool->lock);
        pool++;
    } while (&pool->lock < &g_fast_malloc_pool[4].lock);   // the original tests the lock's address against one past the 4th pool's lock

    g_fast_malloc_ready = 0;
}
#pragma optimize("", on)
