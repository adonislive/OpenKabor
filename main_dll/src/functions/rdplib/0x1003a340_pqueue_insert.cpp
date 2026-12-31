#include <stdlib.h>
#include "rdplib.h"

// 0x1003a340 pqueue_insert (the Mac client's name) -- puts an item into the heap by its link; a full heap grows by grow_size. Returns 0, or 1 without
// memory
unsigned int __cdecl pqueue_insert(pqueue_t* heap, qlink* newElement)
{
    int result = 0;
    if (heap->next_element == heap->array_size) {
        void* newHeapArray = realloc(heap->array, (heap->grow_size + heap->array_size) * 4);  // 0x1004263e
        if (newHeapArray == 0)
            result = 1;
        else {
            heap->array = (qlink**)newHeapArray;
            heap->array_size = heap->array_size + heap->grow_size;
        }
    }
    if (result == 0) {
        heap->array[heap->next_element] = newElement;
        newElement->index = heap->next_element;
        unsigned int currentIndex = heap->next_element;
        while (currentIndex > 0) {
            unsigned int parentIndex = (currentIndex - 1) >> 1;
            int comparisonResult = heap->keycmp(
                heap->array[currentIndex]->key,
                heap->array[parentIndex]->key);
            if (comparisonResult >= 0) break;
            qlink* tempElement = heap->array[currentIndex];
            heap->array[currentIndex] = heap->array[parentIndex];
            heap->array[parentIndex] = tempElement;
            heap->array[currentIndex]->index = currentIndex;
            heap->array[parentIndex]->index = parentIndex;
            currentIndex = parentIndex;
        }
        heap->next_element = heap->next_element + 1;
    }
    return result;
}
