#include <stdlib.h>
#include "rdplib.h"

// 0x1003a2e0 pqueue_create (the Mac client's name) -- makes an empty heap with room for grow_size items. Returns 0, or 1 without memory
unsigned int __cdecl pqueue_create(pqueue_t* heap, unsigned int grow_size, keycmp_f keycmp)
{
    int result = 0;
    heap->grow_size = grow_size;
    heap->next_element = 0;
    heap->array_size = grow_size;
    heap->keycmp = keycmp;
    heap->array = (qlink**)malloc(grow_size * sizeof(qlink*));  // 0x1003f495
    if (heap->array == 0) {
        result = 1;
    }
    return result;
}
