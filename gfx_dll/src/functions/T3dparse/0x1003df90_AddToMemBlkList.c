/* 0x1003df90 AddToMemBlkList: one block of memory more in a list of them; returns 1 for a NULL one, or without memory for a longer list. */
#include "T3dparse.h"

__inline int __cdecl AddToMemBlkList(T3D_PARSECONTEXT* parser, List* list, void* block)   /* 0x1003df90 */
{
    if (!block) {
        _t3dParseError(parser, "can not add NULL to memory block list");
        return 1;
    }
    if (list->length >= list->room && growList(list, list->length + 10)) {
        _t3dParseError(parser, "out of memory");
        return 1;
    }
    *(void**)addListItem(list) = block;
    return 0;
}

/* Inline, as in the parser's file: the linker keeps one of the two copies, the one that comes first. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) int (__cdecl* g_writeOut_AddToMemBlkList)(T3D_PARSECONTEXT*, List*, void*) = AddToMemBlkList;
