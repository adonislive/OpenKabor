/* 0x1003e080 newListNorm: sets up a list; returns 1 when there are items in it already, or when the room asked for is more than 100 MB
   (t3dAllocateMemory 0x10081140 refuses that; without memory it ends the program), else 0. Named as in the PPC client,
   initializeMemoryBuffer here before. */
#include "T3dparse.h"

__inline int __cdecl newListNorm(List* list, int size, int room)   /* 0x1003e080 */
{
    if (list->room && list->itemSize && list->length && list->items)
        return 1;
    list->room = room;
    list->itemSize = size;
    if (room)
        list->items = (char*)t3dAllocateMemory(size * room);
    else
        list->items = NULL;
    list->length = 0;
    if (!list->items && room)
        return 1;
    return 0;
}

/* Inline, as in the parser's file: the linker keeps one of the two copies, the one that comes first. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) int (__cdecl* g_writeOut_newListNorm)(List*, int, int) = newListNorm;
