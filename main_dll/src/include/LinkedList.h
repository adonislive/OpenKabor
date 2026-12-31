// LinkedList.h -- the linked list in which UI, Text and Fonts keep their things (0x10034360..0x100344d0); Chat, News and Image use those
// lists too. The names are ours.
#ifndef LINKEDLIST_H
#define LINKEDLIST_H

struct LinkedListNode {                 // 12 bytes, malloc'd
    LinkedListNode *previous;           // +0x00
    void *data;                         // +0x04: what the list holds; it is not freed with the node
    LinkedListNode *next;               // +0x08
};

struct LinkedList {
    LinkedListNode *first;              // +0x00
    LinkedListNode *last;               // +0x04
    int count;                          // +0x08
};

void __cdecl initializeLinkedList(LinkedList *list);
LinkedListNode * __cdecl insertLinkedListNodeAfter(LinkedList *list, LinkedListNode *after, void *data);
LinkedListNode * __cdecl insertLinkedListNodeBefore(LinkedList *list, LinkedListNode *before, void *data);
void * __cdecl removeLinkedListNode(LinkedList *list, LinkedListNode *node);
void __cdecl clearLinkedList(LinkedList *list);

#endif
