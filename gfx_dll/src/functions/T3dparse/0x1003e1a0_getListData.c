/* 0x1003e1a0 getListData: an item of a list by its number; NULL when the list has no room for that number. Named as in the PPC client,
   getArrayElementOffset here before. */
#include "T3dparse.h"

__inline void* __cdecl getListData(List* list, int index)   /* 0x1003e1a0 */
{
    return getListItem(list, index);
}

/* Inline, as in the parser's file: the linker keeps one of the two copies, the one that comes first. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) void* (__cdecl* g_writeOut_getListData)(List*, int) = getListData;
