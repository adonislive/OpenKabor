/* 0x1003e150 deleteList: frees a list's items and empties it. Named as in the PPC client, freeGraphicsResource here before. */
#include "T3dparse.h"

__inline void __cdecl deleteList(List* list)   /* 0x1003e150 */
{
    t3dFreeMemory(list->items);
    list->items = NULL;
    list->room = 0;
    list->itemSize = 0;
    list->length = 0;
}

/* Inline, as in the parser's file: the linker keeps one of the two copies, the one that comes first. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) void (__cdecl* g_writeOut_deleteList)(List*) = deleteList;
