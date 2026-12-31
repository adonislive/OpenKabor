#include "rdplib.h"

// 0x10039f80 list_init (the Mac client's name) -- sets up an empty list. link_offset and key_offset: where an item has its link and its key; keycmp may
// be 0 for a list that isn't sorted
void __cdecl list_init(list_t* list, unsigned int link_offset, unsigned int key_offset, keycmp_f keycmp)
{
    list->head = 0;
    list->tail = 0;
    list->link_offset = link_offset;
    list->key_offset = key_offset;
    list->keycmp = keycmp;
    list->size = 0;
}
