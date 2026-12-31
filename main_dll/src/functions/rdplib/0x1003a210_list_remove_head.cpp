#include "rdplib.h"

// 0x1003a210 list_remove_head (the Mac client's name) -- takes the first item off the list. Returns it, or 0
void* __cdecl list_remove_head(list_t* list)
{
    void* item = list->head == 0 ? 0 : (char*)list->head - list->link_offset;
    if (list->head) {   // not item: the DLL tests list->head twice
        list->head = list->head->next;
        if (list->head == 0)
            list->tail = 0;
        else
            list->head->prev = 0;
        list->size--;
    }
    return item;
}
