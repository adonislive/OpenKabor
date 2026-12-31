// 0x00561600 pqueue_insert
// Source shape: /Ot, a plain while, and one return of `result`: it is 0 or 1, not folded, and live across the
// comparator calls, so it takes callee-saved EBP.

#include <stdlib.h>  // realloc (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00561600
unsigned int __cdecl pqueue_insert(pqueue_t* heap, qlink* newElement)
{
    pqueue_t* q = heap;
    qlink* link = newElement;
    int result = 0;
    if (q->next_element == q->array_size) {
        void* newHeapArray = realloc(q->array, (q->grow_size + q->array_size) * 4);  // 0x005c80e5
        if (newHeapArray == 0)
            result = 1;
        else {
            q->array = (qlink**)newHeapArray;
            q->array_size = q->array_size + q->grow_size;
        }
    }
    if (result == 0) {
        q->array[q->next_element] = link;
        link->index = q->next_element;
        unsigned int currentIndex = q->next_element;
        while (currentIndex > 0) {
            unsigned int parentIndex = (currentIndex - 1) >> 1;
            int comparisonResult = q->keycmp(
                q->array[currentIndex]->key,
                q->array[parentIndex]->key);
            if (comparisonResult >= 0) break;
            qlink* tempElement = q->array[currentIndex];
            q->array[currentIndex] = q->array[parentIndex];
            q->array[parentIndex] = tempElement;
            q->array[currentIndex]->index = currentIndex;
            q->array[parentIndex]->index = parentIndex;
            currentIndex = parentIndex;
        }
        q->next_element = q->next_element + 1;
    }
    return result;
}
#pragma optimize("", on)
