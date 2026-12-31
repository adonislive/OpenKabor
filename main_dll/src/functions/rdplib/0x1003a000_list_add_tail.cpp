#include "rdplib.h"

// 0x1003a000 list_add_tail (the Mac client's name) -- puts an item at the end of the list
void __cdecl list_add_tail(list_t* list, void* item)
{
    rdp_link_t* link = item == 0 ? 0 : (rdp_link_t*)((char*)item + list->link_offset);
    link->next = 0;
    link->prev = list->tail;
    list->tail = link;
    if (list->head == 0)
        list->head = link;
    else
        link->prev->next = link;
    list->size++;
}
