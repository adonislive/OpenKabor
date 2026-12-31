// pqueue_siftdown 0x00561740 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00561820
void __cdecl pqueue_resort_by_link(pqueue_t* heap, qlink* elementIndex)
{
    pqueue_t* q = heap;
    unsigned int currentIndex = elementIndex->index;
    unsigned int bubbleUpIndex = currentIndex;
    while (bubbleUpIndex > 0) {
        unsigned int parentIndex = (bubbleUpIndex - 1) >> 1;
        int compareResult = q->keycmp(
            q->array[bubbleUpIndex]->key,
            q->array[parentIndex]->key);
        if (compareResult >= 0) break;
        qlink** array = q->array;
        qlink* tempElement = array[bubbleUpIndex];
        array[bubbleUpIndex] = array[parentIndex];
        q->array[parentIndex] = tempElement;
        q->array[bubbleUpIndex]->index = bubbleUpIndex;
        q->array[parentIndex]->index = parentIndex;
        bubbleUpIndex = parentIndex;
    }
    pqueue_siftdown(heap, currentIndex);   // 0x00561740
}
#pragma optimize("", on)
