#include "rdplib.h"

// 0x10039fb0 list_add_head (the Mac client's name) -- puts an item at the front of the list
void __cdecl list_add_head(list_t* list, void* item)
{
    rdp_link_t* link = item == 0 ? 0 : (rdp_link_t*)((char*)item + list->link_offset);
    link->next = list->head;
    link->prev = 0;
    list->head = link;
    if (list->tail == 0)
        list->tail = link;
    else
        link->next->prev = link;
    list->size++;
}
