/* 0x1003dd90 AddToRenderList: one way of drawing more in a list of them; returns 1 for a NULL one, or without memory for a longer list. */
#include "T3dparse.h"
#include "t3dParseBinaryRenderInfo.h"

__inline int __cdecl AddToRenderList(T3D_PARSECONTEXT* parser, List* list, T3D_RENDERINFO* render)   /* 0x1003dd90 */
{
    if (!render) {
        _t3dParseError(parser, "can not add NULL to render list");
        return 1;
    }
    if (list->length >= list->room && growList(list, list->length + 10)) {
        _t3dParseError(parser, "out of memory");
        return 1;
    }
    *(T3D_RENDERINFO*)addListItem(list) = *render;
    return 0;
}

/* Inline, as in the parser's file: the linker keeps one of the two copies, the one that comes first. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) int (__cdecl* g_writeOut_AddToRenderList)(T3D_PARSECONTEXT*, List*, T3D_RENDERINFO*) = AddToRenderList;
