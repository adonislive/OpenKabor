#include <stdlib.h>
#include "LinkedList.h"

// 0x10034370 -- puts data into the list after a node, or at the end when no node is given. Returns the new node, 0 when there is no memory.
// Mistake of the DLL: after a given node the new one can't be found going forward, because that node's next stays as it was; no harm, because no
// caller gives a node.
LinkedListNode * __cdecl insertLinkedListNodeAfter(LinkedList *list, LinkedListNode *after, void *data)
{
    LinkedListNode *node = (LinkedListNode *)malloc(sizeof(LinkedListNode));
    if (node != 0) {
        node->data = data;
        if (after != 0) {
            node->previous = after;
            node->next = after->next;
            after->next = node->next;   // Mistake of the DLL: not the new node
            if (node->next != 0)
                node->next->previous = node;
            else
                list->last = node;
        }
        else {
            node->previous = list->last;
            node->next = 0;
            if (node->previous != 0)
                node->previous->next = node;
            else
                list->first = node;
            list->last = node;
        }
        list->count++;
    }
    return node;
}
