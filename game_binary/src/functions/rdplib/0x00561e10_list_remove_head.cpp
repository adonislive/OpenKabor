
// 0x00561e10 list_remove_head
// __cdecl, 1 param (list), returns dequeued node's data or 0
// Source shape: size-- written ONCE after a unified if/else. Register allocation runs
// on the pre-tail-duplication IR, so a single decrement keeps list's use-weight
// below node's -> node claims ECX, list takes EDX (matches original). The compiler
// then tail-duplicates the decrement into both branches itself.

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00561e10
void* __cdecl list_remove_head(list_t* l)
{
    void* data = 0;
    rdp_link_t* node = l->head;
    if (node) {
        data = node->item;
        node = node->next;
        l->head = node;
        if (node == 0) {
            l->tail = 0;
        } else {
            node->prev = 0;
        }
        l->size = l->size - 1;
    }
    return data;
}
#pragma optimize("", on)
