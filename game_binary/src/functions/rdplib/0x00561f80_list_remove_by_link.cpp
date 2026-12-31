// 0x00561f80 list_remove_by_link: unlinks the link and returns its item

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)

// 0x00561f80
void* list_remove_by_link(list_t* list, rdp_link_t* link)
{
    int val;
    if (link->prev == 0) {
        val = 0;
        rdp_link_t* n = list->head;
        if (n == 0) goto done;
        val = (int)n->item;
        n = n->next;
        list->head = n;
        if (n == 0) {
            list->tail = n;
        } else {
            n->prev = 0;
        }
        list->size--;
        return (void*)val;
    }
    if (link->next == 0) {
        val = 0;
        rdp_link_t* n = list->tail;
        if (n == 0) goto done;
        val = (int)n->item;
        n = n->prev;
        list->tail = n;
        if (n == 0) {
            list->head = n;
        } else {
            n->next = 0;
        }
        list->size--;
        return (void*)val;
    }
    // MIDDLE
    link->prev->next = link->next;
    link->next->prev = link->prev;
    val = (int)link->item;
    list->size--;
done:
    return (void*)val;
}
