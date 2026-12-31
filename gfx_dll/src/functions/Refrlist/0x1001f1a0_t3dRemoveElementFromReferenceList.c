/* 0x1001f1a0 t3dRemoveElementFromReferenceList: takes the reference at a position out of a list; those behind it move one down. Gives 0,
   or -49858 when the list has no such position. */
#include "World.h"

#include <string.h>

int __cdecl t3dRemoveElementFromReferenceList(unsigned int position, ReferenceList* list)   /* 0x1001f1a0 */
{
    void** place;
    int result = 0;

    if (position < list->numReferences) {
        list->numReferences--;
        if (position < list->numReferences) {
            place = &list->references[position];
            memcpy(place, place + 1, (list->numReferences - position) * sizeof(void*));
        }
    } else
        result = -49858;
    return result;
}
