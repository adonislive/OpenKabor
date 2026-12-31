#include <stdlib.h>
#include "LinkedList.h"

// 0x100343e0 -- puts data into the list before a node, or at the start when no node is given. Returns the new node, 0 when there is no memory
LinkedListNode * __cdecl insertLinkedListNodeBefore(LinkedList *list, LinkedListNode *before, void *data)
{
    LinkedListNode *node = (LinkedListNode *)malloc(sizeof(LinkedListNode));
    if (node != 0) {
        node->data = data;
        if (before != 0) {
            node->previous = before->previous;
            node->next = before;
            if (node->previous != 0)
                node->previous->next = node;
            else
                list->first = node;
            node->next->previous = node;
        }
        else {
            node->previous = 0;
            node->next = list->first;
            list->first = node;
            if (node->next != 0)
                node->next->previous = node;
            else
                list->last = node;
        }
        list->count++;
    }
    return node;
}
