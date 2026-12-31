/* 0x1003e0f0 reallocList: more room in a list. Without memory it returns 1; the list has then lost its items but says that it
   has the new room. Named as in the PPC client, resizeMemoryBuffer here before. */
#include "T3dparse.h"

__inline int __cdecl reallocList(List* list, int room)   /* 0x1003e0f0 */
{
    return growList(list, room);
}

/* Inline, as in the parser's file: the linker keeps one of the two copies, the one that comes first. The pointer makes the compiler write it
   out; the linker drops the pointer. */
__declspec(selectany) int (__cdecl* g_writeOut_reallocList)(List*, int) = reallocList;
