/* 0x1003dea0 AddToSpriteInstList: one sprite more in a list of them; returns 1 for a NULL one, or without memory for a longer list. Named
   as in the PPC client, addSpriteToCollection here before; its two neighbours are AddToRenderList and AddToMemBlkList. */
#include "T3dparse.h"

int __cdecl AddToSpriteInstList(T3D_PARSECONTEXT* parser, List* list, void* sprite)   /* 0x1003dea0 */
{
    if (!sprite) {
        _t3dParseError(parser, "can not add NULL to sprite inst list");
        return 1;
    }
    if (list->length >= list->room && growList(list, list->length + 10)) {
        _t3dParseError(parser, "out of memory");
        return 1;
    }
    *(void**)addListItem(list) = sprite;
    return 0;
}
