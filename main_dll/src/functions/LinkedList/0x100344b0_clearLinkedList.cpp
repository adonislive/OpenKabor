#include "LinkedList.h"

// 0x100344b0 -- takes all nodes out of the list; their data is not freed
void __cdecl clearLinkedList(LinkedList *list)
{
    while (list->count != 0)
        removeLinkedListNode(list, list->first);
}
