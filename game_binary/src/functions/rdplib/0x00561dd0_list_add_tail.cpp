
// 0x00561dd0 list_add_tail
// __cdecl free function, 2 stack args: list_t* l, rdp_link_t* link

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)

// 0x00561dd0
void __cdecl list_add_tail(list_t* l, rdp_link_t* link)
{
    link->next = 0;
    link->prev = l->tail;
    l->tail = link;
    if (l->head == 0) {
        l->head = link;
        l->size = l->size + 1;
        return;
    }
    link->prev->next = link;
    l->size = l->size + 1;
}
