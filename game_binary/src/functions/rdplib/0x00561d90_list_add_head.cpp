
// 0x00561d90 list_add_head

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)

// 0x00561d90
void list_add_head(list_t* l, rdp_link_t* link) {
  rdp_link_t* headNode;
  headNode = l->head;
  link->prev = 0;
  link->next = headNode;
  l->head = link;
  if (l->tail == 0) {
    l->tail = link;
    l->size = l->size + 1;
    return;
  }
  link->next->prev = link;
  l->size = l->size + 1;
  return;
}
