/* 0x1003e1c0 nextListData: one item more in a list, not filled yet; NULL without memory. Named as in the PPC client,
   allocateArrayElement here before. */
#include "T3dparse.h"

__inline void* __cdecl nextListData(List* list)   /* 0x1003e1c0 */
{
    return addListItem(list);
}

/* Inline, as in the parser's file: the linker keeps one of the two copies, the one that comes first. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) void* (__cdecl* g_writeOut_nextListData)(List*) = nextListData;
