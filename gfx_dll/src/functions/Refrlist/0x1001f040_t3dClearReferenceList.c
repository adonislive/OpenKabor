/* 0x1001f040 t3dClearReferenceList: empties a list; its memory stays for the next use. Gives 0. */
#include "World.h"

int __cdecl t3dClearReferenceList(ReferenceList* list)   /* 0x1001f040 */
{
    list->numReferences = 0;
    return 0;
}
