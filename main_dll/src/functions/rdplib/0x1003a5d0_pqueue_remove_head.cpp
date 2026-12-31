#include "rdplib.h"

// 0x1003a5d0 pqueue_remove_head (the Mac client's name) -- takes the item with the smallest key out of the heap. Returns it, or 0
void* __cdecl pqueue_remove_head(pqueue_t* heap)
{
    void* result = 0;
    unsigned int count = heap->next_element;
    if (count > 0) {
        qlink* firstNode = heap->array[0];
        void* item = firstNode->item;
        unsigned int newCount = count - 1;
        heap->next_element = newCount;
        if (newCount != 0) {
            heap->array[0] = heap->array[newCount];
            heap->array[0]->index = 0;
            pqueue_siftdown(heap, 0);   // 0x1003a480
        }
        result = item;
    }
    return result;
}
