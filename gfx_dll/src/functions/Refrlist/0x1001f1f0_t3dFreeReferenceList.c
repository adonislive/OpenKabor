/* 0x1001f1f0 t3dFreeReferenceList: frees a list's memory, but not what the references point to; the list is empty then and can be used
   again. Gives 0. */
#include "World.h"

void __cdecl t3dFreeMemory(void* memory);                                           /* 0x100813a0 */

int __cdecl t3dFreeReferenceList(ReferenceList* list)   /* 0x1001f1f0 */
{
    t3dFreeMemory(list->references);
    list->numReferences = 0;
    list->maxReferences = 0;
    list->references = 0;
    return 0;
}
