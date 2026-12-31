#include "rdplib.h"

// 0x1003a250 list_remove_by_link (the Mac client's name) -- takes an item out of the list, wherever it stands. Returns it
void* __cdecl list_remove_by_link(list_t* list, void* item)
{
    rdp_link_t* link = item == 0 ? 0 : (rdp_link_t*)((char*)item + list->link_offset);
    if (list->head == link) {
        if (list->head) {
            list->head = list->head->next;
            if (list->head == 0)
                list->tail = 0;
            else
                list->head->prev = 0;
            list->size--;
        }
    } else if (list->tail == link) {
        if (list->tail) {
            list->tail = list->tail->prev;
            if (list->tail == 0)
                list->head = 0;
            else
                list->tail->next = 0;
            list->size--;
        }
    } else {
        link->prev->next = link->next;
        link->next->prev = link->prev;
        list->size--;
    }
    return item;
}
