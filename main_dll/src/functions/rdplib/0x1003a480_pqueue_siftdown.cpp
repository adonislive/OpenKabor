#include "rdplib.h"

// 0x1003a480 pqueue_siftdown (the Mac client's name) -- moves the item in slot startIndex down until none below it has a smaller key
void __cdecl pqueue_siftdown(pqueue_t* heap, unsigned int startIndex)
{
    unsigned int leftChildIndex = startIndex * 2 + 1;
    unsigned int rightChildIndex = leftChildIndex + 1;
    while (leftChildIndex < heap->next_element) {
        int comparisonResult = heap->keycmp(
            heap->array[startIndex]->key,
            heap->array[leftChildIndex]->key);
        if (rightChildIndex >= heap->next_element) {
            if (comparisonResult > 0) {
                qlink** base = heap->array;
                qlink* element = base[startIndex];
                base[startIndex] = base[leftChildIndex];
                heap->array[leftChildIndex] = element;
                heap->array[startIndex]->index = startIndex;
                heap->array[leftChildIndex]->index = leftChildIndex;
            }
            return;
        }
        int rightChildComparison = heap->keycmp(
            heap->array[startIndex]->key,
            heap->array[rightChildIndex]->key);
        if (comparisonResult <= 0 && rightChildComparison <= 0) {
            return;
        }
        int cmp = heap->keycmp(
            heap->array[leftChildIndex]->key,
            heap->array[rightChildIndex]->key);
        unsigned int smallerChildIndex;
        if (cmp < 0) {
            smallerChildIndex = leftChildIndex;
        } else {
            smallerChildIndex = rightChildIndex;
        }
        qlink** base = heap->array;
        qlink* tempNodePtr = base[startIndex];
        base[startIndex] = base[smallerChildIndex];
        heap->array[smallerChildIndex] = tempNodePtr;
        heap->array[startIndex]->index = startIndex;
        heap->array[smallerChildIndex]->index = smallerChildIndex;
        startIndex = smallerChildIndex;
        leftChildIndex = startIndex * 2 + 1;
        rightChildIndex = leftChildIndex + 1;
    }
}
