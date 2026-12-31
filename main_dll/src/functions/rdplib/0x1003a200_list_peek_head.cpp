#include "rdplib.h"

// 0x1003a200 -- the first item of the list, which stays there, or 0
void* __cdecl list_peek_head(list_t* list)
{
    return list->head == 0 ? 0 : (char*)list->head - list->link_offset;
}
