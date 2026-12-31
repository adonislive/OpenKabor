// 0x00561740 pqueue_siftdown
#include "rdplib.h"   // rdplib declarations (real names, one header)

#pragma optimize("t", on)
// 0x00561740
void __cdecl pqueue_siftdown(pqueue_t* heap, unsigned int startIndex)
{
    pqueue_t* q = heap;
    unsigned int leftChildIndex = startIndex * 2 + 1;
    unsigned int rightChildIndex = leftChildIndex + 1;
    int comparisonResult = 0;
    while (leftChildIndex < q->next_element) {
        comparisonResult = q->keycmp(
            q->array[startIndex]->key,
            q->array[leftChildIndex]->key);
        if (rightChildIndex >= q->next_element) goto leftonly;
        {
            int rightChildComparison = q->keycmp(
                q->array[startIndex]->key,
                q->array[rightChildIndex]->key);
            if (comparisonResult <= 0 && rightChildComparison <= 0) {
                return;
            }
        }
        {
            int cmp = q->keycmp(
                q->array[leftChildIndex]->key,
                q->array[rightChildIndex]->key);
            unsigned int largerChildIndex;
            if (cmp < 0) {
                largerChildIndex = leftChildIndex;
            } else {
                largerChildIndex = rightChildIndex;
            }
            qlink** base = q->array;
            qlink* tempNodePtr = base[startIndex];
            base[startIndex] = base[largerChildIndex];
            q->array[largerChildIndex] = tempNodePtr;
            q->array[startIndex]->index = startIndex;
            q->array[largerChildIndex]->index = largerChildIndex;
            startIndex = largerChildIndex;
            leftChildIndex = startIndex * 2 + 1;
            rightChildIndex = leftChildIndex + 1;
        }
    }
    return;
leftonly:
    if (0 < comparisonResult) {
        qlink** base = q->array;
        qlink* element = base[startIndex];
        base[startIndex] = base[leftChildIndex];
        q->array[leftChildIndex] = element;
        q->array[startIndex]->index = startIndex;
        q->array[leftChildIndex]->index = leftChildIndex;
    }
    return;
}
#pragma optimize("", on)
