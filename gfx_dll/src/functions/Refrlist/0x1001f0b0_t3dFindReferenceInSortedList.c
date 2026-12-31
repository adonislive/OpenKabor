/* 0x1001f0b0 t3dFindReferenceInSortedList: looks for a reference in a list that is in the order of the addresses. Gives 1 and its
   position, or 0 and the position it would have (for t3dInsertReferenceIntoList 0x1001f100). */
#include "World.h"

int __cdecl t3dFindReferenceInSortedList(void* reference, ReferenceList* list, int* position)   /* 0x1001f0b0 */
{
    int low = 0;
    int high = list->numReferences;
    int middle;

    while (high > low) {
        middle = (high + low) >> 1;
        if (list->references[middle] == reference) {
            *position = middle;
            return 1;
        }
        if (list->references[middle] > reference)
            high = middle;
        else
            low = middle + 1;
    }
    *position = low;
    return 0;
}
