/* 0x1003e170 resetList: makes a list an empty one; what it held is not freed. Named as in the PPC client, initializeVector here before. */
#include "T3dparse.h"

__inline void __cdecl resetList(List* list)   /* 0x1003e170 */
{
    list->items = NULL;
    list->room = 0;
    list->itemSize = 0;
    list->length = 0;
}

/* Inline, as in the parser's file: the linker keeps one of the two copies, the one that comes first. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) void (__cdecl* g_writeOut_resetList)(List*) = resetList;
