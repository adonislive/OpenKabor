// 0x00561e50 list_insert: puts the link in key order (the list's keycmp); a link that sorts last goes on the tail
// Source shape: the if/else bodies are in the original's branch direction
#include "rdplib.h"   // rdplib declarations (real names, one header)
typedef int (__cdecl *CompareFunc)(int, int);
#pragma optimize("t", on)
// 0x00561e50
void __cdecl list_insert(list_t* list, rdp_link_t* link)
{
    rdp_link_t* head = list->head;
    if (head != 0 && ((CompareFunc)list->keycmp)((int)head->key, (int)link->key) <= 0) {   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        if (((CompareFunc)list->keycmp)((int)list->tail->key, (int)link->key) <= 0) {   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            link->next = 0;
            link->prev = list->tail;
            list->tail = link;
            if (list->head == 0) {
                list->head = link;
            } else {
                link->prev->next = link;
            }
            list->size = list->size + 1;
            return;
        }
        rdp_link_t* current = list->head->next;
        int r = ((CompareFunc)list->keycmp)((int)current->key, (int)link->key);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        while (r <= 0) {
            current = current->next;
            r = ((CompareFunc)list->keycmp)((int)current->key, (int)link->key);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        }
        link->next = current;
        link->prev = current->prev;
        current->prev = link;
        link->prev->next = link;
        list->size = list->size + 1;
        return;
    }
    link->next = list->head;
    link->prev = 0;
    list->head = link;
    if (list->tail == 0) {
        list->tail = link;
    } else {
        link->next->prev = link;
    }
    list->size = list->size + 1;
    return;
}
#pragma optimize("", on)
