#include "rdplib.h"

// 0x1003a610 pqueue_peek_head (the Mac client's name) -- the item with the smallest key, which stays there, or 0
void* __cdecl pqueue_peek_head(pqueue_t* heap)
{
    void* result = 0;
    if (heap->next_element > 0) {
        result = heap->array[0]->item;
    }
    return result;
}
