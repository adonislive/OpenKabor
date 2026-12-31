/* 0x1001f100 t3dInsertReferenceIntoList: puts a reference at a position of a list; those from there on move one up. A position behind the
   end means the end. When the list is full it first gets room for a quarter more and one. Gives 0, or -49858 when memory is too short for
   that. */
#include "World.h"

#include <string.h>

void* __cdecl t3dReallocateMemory(void* old, unsigned int size);                 /* 0x10081280 */

int __cdecl t3dInsertReferenceIntoList(void* reference, ReferenceList* list, unsigned int position)   /* 0x1001f100 */
{
    void** memory;
    void** place;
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
        if (position < list->numReferences) {
            place = &list->references[position];
            memmove(place + 1, place, (list->numReferences - position) * sizeof(void*));
            *place = reference;
            list->numReferences++;
        } else {
            list->references[list->numReferences] = reference;
            list->numReferences++;
        }
    }
    return result;
}
