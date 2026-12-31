
// 0x005613b0 fast_free: ptr = a pointer fast_malloc (0x005611b0) returned; its 8-byte
// fast_malloc_block_header_t (pool, size) sits just before it

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

extern "C" void __cdecl free(void*);
// list_add_head 0x00561d90 (rdplib.h)

#pragma optimize("t", on)
// 0x005613b0
void __cdecl fast_free(void* ptr)
{
    int* block = (int*)((char*)ptr - 8);   // its fast_malloc_block_header_t
    int pool = ((fast_malloc_block_header_t*)block)->pool;
    if (pool == 4) {
        free(block);
        return;
    }
    ((rdp_link_t*)block)->item = block;   // the freed chunk becomes a link in its pool's list
    umutex_t* cs = &g_fast_malloc_pool[pool].lock;   // 0x0080afe0 for pool 0
    list_t* list = &g_fast_malloc_pool[pool].list;   // 0x0080afcc for pool 0
    EnterCriticalSection(cs);
    list_add_head(list, (rdp_link_t*)block);   // 0x00561d90
    LeaveCriticalSection(cs);
}
