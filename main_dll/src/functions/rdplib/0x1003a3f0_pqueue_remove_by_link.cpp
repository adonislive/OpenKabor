#include "rdplib.h"

// 0x1003a3f0 pqueue_remove_by_link (the Mac client's name) -- takes an item out of the heap by its link. Returns it
void* __cdecl pqueue_remove_by_link(pqueue_t* heap, qlink* link)
{
    unsigned int indexToRemove = link->index;
    qlink** array = heap->array;
    void* removedElementData = array[indexToRemove]->item;
    heap->next_element = heap->next_element - 1;
    unsigned int newHeapSize = heap->next_element;
    if (newHeapSize != indexToRemove) {
        array[indexToRemove] = array[newHeapSize];
        heap->array[indexToRemove]->index = indexToRemove;
        pqueue_siftdown(heap, indexToRemove);   // 0x1003a480
        unsigned int siftIdx = indexToRemove;   // a variable of its own, for the DLL's registers
        while (siftIdx > 0) {
            unsigned int parentIndex = (siftIdx - 1) >> 1;
            int comparisonResult = heap->keycmp(
                heap->array[siftIdx]->key,
                heap->array[parentIndex]->key
            );
            if (comparisonResult >= 0) return removedElementData;
            array = heap->array;
            qlink* tempNodePtr = array[siftIdx];
            array[siftIdx] = array[parentIndex];
            heap->array[parentIndex] = tempNodePtr;
            heap->array[siftIdx]->index = siftIdx;
            heap->array[parentIndex]->index = parentIndex;
            siftIdx = parentIndex;
        }
    }
    return removedElementData;
}
