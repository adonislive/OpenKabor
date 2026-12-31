/* 0x1003e190 getListPtr: a list's items. Named as in the PPC client, getListItems here before. */
#include "T3dparse.h"

__inline void* __cdecl getListPtr(List* list)   /* 0x1003e190 */
{
    return list->items;
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code (_t3dParseFileName 0x100304f0). The pointer
   makes the compiler write it out; the linker drops the pointer. */
__declspec(selectany) void* (__cdecl* g_writeOut_getListPtr)(List*) = getListPtr;
