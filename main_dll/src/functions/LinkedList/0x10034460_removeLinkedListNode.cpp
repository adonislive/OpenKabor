#include <stdlib.h>
#include "LinkedList.h"

// 0x10034460 -- takes a node out of the list and frees it. Returns its data
void * __cdecl removeLinkedListNode(LinkedList *list, LinkedListNode *node)
{
    void *data = node->data;
    if (node->previous != 0)
        node->previous->next = node->next;
    else
        list->first = node->next;
    if (node->next != 0)
        node->next->previous = node->previous;
    else
        list->last = node->previous;
    free(node);
    list->count--;
    return data;
}
