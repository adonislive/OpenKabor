#include "rdplib.h"

// 0x1003a560 pqueue_resort_by_link (the Mac client's name) -- puts an item in its right place again after its key has changed
void __cdecl pqueue_resort_by_link(pqueue_t* heap, qlink* link)
{
    unsigned int currentIndex = link->index;
    unsigned int bubbleUpIndex = currentIndex;
    while (bubbleUpIndex > 0) {
        unsigned int parentIndex = (bubbleUpIndex - 1) >> 1;
        int compareResult = heap->keycmp(
            heap->array[bubbleUpIndex]->key,
            heap->array[parentIndex]->key);
        if (compareResult >= 0) break;
        qlink** array = heap->array;
        qlink* tempElement = array[bubbleUpIndex];
        array[bubbleUpIndex] = array[parentIndex];
        heap->array[parentIndex] = tempElement;
        heap->array[bubbleUpIndex]->index = bubbleUpIndex;
        heap->array[parentIndex]->index = parentIndex;
        bubbleUpIndex = parentIndex;
    }
    pqueue_siftdown(heap, currentIndex);   // 0x1003a480
}
