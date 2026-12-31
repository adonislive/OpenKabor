#include "LinkedList.h"

// 0x10034360 -- makes a list empty; what it held is not freed
void __cdecl initializeLinkedList(LinkedList *list)
{
    list->first = 0;
    list->last = 0;
    list->count = 0;
}
