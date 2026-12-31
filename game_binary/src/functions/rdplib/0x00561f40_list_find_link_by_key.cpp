
// 0x00561f40 list_find_link_by_key
// __cdecl, 2 params (list, searchKey), returns the link or 0

#include "rdplib.h"   // rdplib declarations (real names, one header)
typedef int (__cdecl *CompareFunc)(int, int);

#pragma optimize("t", on)
// 0x00561f40
rdp_link_t* __cdecl list_find_link_by_key(list_t* list, const void* searchKey)
{
    rdp_link_t* node = list->head;
    while (node) {
        int result = ((CompareFunc)list->keycmp)((int)node->key, (int)searchKey);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        if (result == 0)
            return node;
        if (list->sorted && result > 0)
            return 0;
        node = node->next;
    }
    return node;
}
#pragma optimize("", on)
