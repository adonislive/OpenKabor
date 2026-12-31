/* 0x1001f050 t3dAddReferenceToList: puts a reference at the end of a list. When it is full it first gets room for a quarter more and one.
   Gives 0, or -49858 when memory is too short for that. */
#include "World.h"

void* __cdecl t3dReallocateMemory(void* old, unsigned int size);                 /* 0x10081280 */

int __cdecl t3dAddReferenceToList(void* reference, ReferenceList* list)   /* 0x1001f050 */
{
    void** memory;
    unsigned int room;
    int result = 0;

    if (list->numReferences >= list->maxReferences) {
        room = list->maxReferences / 4 + list->maxReferences + 1;
        memory = (void**)t3dReallocateMemory(list->references, room * sizeof(void*));
        if (!memory)
            result = -49858;
        else {
            list->references = memory;
            list->maxReferences = room;
        }
    }
    if (!result) {
        list->references[list->numReferences] = reference;
        list->numReferences++;
    }
    return result;
}
