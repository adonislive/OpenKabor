
// 0x005618d0 pqueue_peek_head
// Source shape: next_element is unsigned, so `> 0` is tested with JBE (76), as in the original.
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x005618d0
void* __cdecl pqueue_peek_head(pqueue_t* heapPtr)
{
    pqueue_t* q = heapPtr;
    int result = 0;
    if (q->next_element > 0) {
        result = (int)q->array[0]->item;
    }
    return (void*)result;
}
#pragma optimize("", on)
