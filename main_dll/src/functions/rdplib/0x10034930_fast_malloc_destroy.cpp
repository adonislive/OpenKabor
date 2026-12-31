#include <stdlib.h>
#include "rdplib.h"

// 0x10034930 fast_malloc_destroy (the Mac client's name) -- frees the whole store at once, also the blocks still in use, but not those that
// fast_malloc took from malloc because they were too large for the pools
void __cdecl fast_malloc_destroy()
{
    unsigned int total = 0;   // worked out and never used, but the DLL's bytes need it
    void* chunk = list_remove_head(&g_malloc_memory);   // 0x102a6b20
    while (chunk) {
        free(chunk);
        chunk = list_remove_head(&g_malloc_memory);   // 0x102a6b20
    }
    for (unsigned int i = 0; i < 4; i++) {
        total = total / 2 + g_fast_malloc_pool[i].chunks;    // 0x102a6a20
        DeleteCriticalSection(&g_fast_malloc_pool[i].lock);  // 0x102a6a20
    }
    g_fast_malloc_ready = 0;   // 0x102a5cdc
}
