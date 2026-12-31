// Source shape: in the pool branch the size store comes before `ret = result + 2`, so c2 schedules SUB before ADD,
// and the one `return ret` keeps the shared POP;POP;RET epilogue.
// fast_malloc_raw 0x00561220 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void * __cdecl malloc(unsigned int);  // 0x005c8414 _malloc (the library_names.h prototype)

#pragma optimize("t", on)
// 0x005611b0
void* __cdecl fast_malloc(unsigned int size)
{
    int poolIndex = 0;
    fast_malloc_pool_t* p = g_fast_malloc_pool;   // the old walk: the avail_size fields from 0x80afc4 to 0x80b0a4
    int* result;
    while (&p->avail_size < &g_fast_malloc_pool[4].avail_size) {
        if (size <= p->avail_size) {
            result = ((int*)fast_malloc_raw(poolIndex));
            goto check;
        }
        p++;
        poolIndex++;
    }
check:
    if (poolIndex == 4) {
        result = (int*)malloc(size + sizeof(fast_malloc_block_header_t));  // 0x005c8414
    }
    int* ret = result;
    if (result != 0) {
        ((fast_malloc_block_header_t*)result)->pool = poolIndex;
        if (poolIndex == 4) {
            ((fast_malloc_block_header_t*)result)->size = size;
            return result + 2;   // past the header
        }
        ((fast_malloc_block_header_t*)result)->size = g_fast_malloc_pool[poolIndex].avail_size;   // was ((int*)0x80afc4)[poolIndex * 0xe]
        ret = result + 2;
    }
    return ret;
}
#pragma optimize("", on)
