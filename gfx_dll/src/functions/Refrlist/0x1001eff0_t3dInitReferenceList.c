/* 0x1001eff0 t3dInitReferenceList: makes list an empty list with room for count references. Gives 0, or -49858 when it would need more
   than 100 MB. */
#include "World.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

int __cdecl t3dInitReferenceList(ReferenceList* list, unsigned int count)   /* 0x1001eff0 */
{
    void* memory;
    int result = 0;

    list->type = 0x3c;
    list->numReferences = 0;
    list->maxReferences = 0;
    list->references = 0;
    memory = t3dAllocateMemory(count * sizeof(void*));
    if (!memory)
        result = -49858;
    else {
        list->references = (void**)memory;
        list->maxReferences = count;
    }
    return result;
}
