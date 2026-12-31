#include "rdplib.h"

static __inline void* link_item(list_t* list, rdp_link_t* link)
{
    void* item;
    if (link == 0)
        item = 0;
    else
        item = (char*)link - list->link_offset;
    return item;
}

// 0x1003a1a0 list_find_link_by_key (the Mac client's name) -- the item with this key in a sorted list, or 0
void* __cdecl list_find_link_by_key(list_t* list, void* key)
{
    void* item = 0;
    int cmp = -1;
    rdp_link_t* link;

    for (link = list->head; link && cmp < 0; link = link->next) {
        item = link_item(list, link);
        cmp = list->keycmp(item == 0 ? 0 : (char*)item + list->key_offset, key);
        if (cmp == 0)
            break;
        item = 0;
    }
    return item;
}
