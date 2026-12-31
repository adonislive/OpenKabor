/* 0x1003e240 getListLength: how many items a list has. Named as in the PPC client, getListCount here before. */
#include "T3dparse.h"

__inline int __cdecl getListLength(List* list)   /* 0x1003e240 */
{
    return list->length;
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code (0x10019040). The pointer makes the compiler
   write it out; the linker drops the pointer. */
__declspec(selectany) int (__cdecl* g_writeOut_getListLength)(List*) = getListLength;
