
// 0x00561890 pqueue_remove_head
#include "rdplib.h"   // rdplib declarations (real names, one header)
// pqueue_siftdown 0x00561740 (rdplib.h)

#pragma optimize("t", on)
// 0x00561890
void* __cdecl pqueue_remove_head(pqueue_t* heap)
{
    pqueue_t* q = heap;
    int result = 0;
    unsigned int count = q->next_element;
    if (count > 0) {
        qlink* firstNode = q->array[0];
        int extractedValue = (int)firstNode->item;
        unsigned int newCount = count - 1;
        q->next_element = newCount;
        if (newCount != 0) {
            q->array[0] = q->array[newCount];
            q->array[0]->index = 0;
            pqueue_siftdown(heap, 0);   // 0x00561740
        }
        result = extractedValue;
    }
    return (void*)result;
}
#pragma optimize("", on)
