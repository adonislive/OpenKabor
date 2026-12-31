// 0x005616b0 pqueue_remove_by_link
// Source shape: the loop index is a separate, later variable (siftIdx), for the register tie-break; the original's
// registers: ESI the new size (initialNewSize), then each parentIndex; EDI the heap; EBX the index (indexToRemove,
// then siftIdx); EBP the removed item (removedElementData).
// pqueue_siftdown 0x00561740 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x005616b0
void* __cdecl pqueue_remove_by_link(pqueue_t* heap, qlink* elementIndex)
{
    pqueue_t* q = heap;
    unsigned int indexToRemove = elementIndex->index;
    qlink** array = q->array;
    unsigned int initialNewSize = q->next_element - 1;
    void* removedElementData = array[indexToRemove]->item;
    q->next_element = initialNewSize;
    unsigned int newHeapSize = q->next_element;  // next_element read again after the store; the build copies the stored ESI (mov ecx, esi)
    if (newHeapSize != indexToRemove) {
        array[indexToRemove] = array[newHeapSize];
        q->array[indexToRemove]->index = indexToRemove;
        pqueue_siftdown(heap, indexToRemove);   // 0x00561740
        unsigned int siftIdx = indexToRemove;
        while (siftIdx > 0) {
            unsigned int parentIndex = (siftIdx - 1) >> 1;
            int heapArrayBase = q->keycmp(
                q->array[siftIdx]->key,
                q->array[parentIndex]->key
            );
            if (heapArrayBase >= 0) return removedElementData;
            array = q->array;
            qlink* tempNodePtr = array[siftIdx];
            array[siftIdx] = array[parentIndex];
            q->array[parentIndex] = tempNodePtr;
            q->array[siftIdx]->index = siftIdx;
            q->array[parentIndex]->index = parentIndex;
            siftIdx = parentIndex;
        }
    }
    return removedElementData;
}
#pragma optimize("", on)
