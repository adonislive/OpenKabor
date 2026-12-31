#include "rdplib.h"

// The DLL has these two expanded in list_insert, so they are inline here; everywhere else they are called.
inline void __cdecl list_add_head(list_t* list, void* item)   // 0x10039fb0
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
inline void __cdecl list_add_tail(list_t* list, void* item)   // 0x1003a000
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
// The key of the item that a link belongs to, or 0 (our name). A function and not a macro, because the DLL tests the head twice.
static __inline void* link_key(list_t* list, rdp_link_t* link) { return link == 0 ? 0 : (list->key_offset - list->link_offset + (char*)link); }

// 0x1003a050 list_insert (the Mac client's name) -- puts an item into a sorted list, after those with the same key
void __cdecl list_insert(list_t* list, void* item)
{
    if (list->head == 0 || list->keycmp(link_key(list, list->head), item == 0 ? 0 : (char*)item + list->key_offset) > 0) {
        list_add_head(list, item);   // 0x10039fb0
        return;
    }
    if (list->keycmp(link_key(list, list->tail), item == 0 ? 0 : (char*)item + list->key_offset) <= 0) {
        list_add_tail(list, item);   // 0x1003a000
        return;
    }
    rdp_link_t* node = list->head->next;
    rdp_link_t* link = item == 0 ? 0 : (rdp_link_t*)((char*)item + list->link_offset);
    while (list->keycmp(link_key(list, node), item == 0 ? 0 : (char*)item + list->key_offset) <= 0)
        node = node->next;
    link->next = node;
    link->prev = node->prev;
    node->prev = link;
    link->prev->next = link;
    list->size++;
}
