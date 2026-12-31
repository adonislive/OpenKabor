#include <stdlib.h>
#include "rdplib.h"

// 0x1003a320 pqueue_destroy (the Mac client's name) -- frees the heap's array; the items stay as they are
void __cdecl pqueue_destroy(pqueue_t* heap)
{
    if (heap->array) {
        free(heap->array);   // 0x1003f5cf
        heap->array = 0;
    }
}
