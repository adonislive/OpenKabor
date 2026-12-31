
// 0x005615c0 pqueue_create: an empty heap with room for grow_size links


#include <stdlib.h>  // malloc (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)

#pragma optimize("t", on)
// 0x005615c0
unsigned int __cdecl pqueue_create(pqueue_t* q, unsigned int grow_size, keycmp_f keycmp) {
    int result = 0;
    q->grow_size = grow_size;
    q->next_element = result;
    q->array_size = grow_size;
    q->keycmp = keycmp;
    q->array = (qlink**)malloc(grow_size * 4);  // 0x005c8414
    if (q->array == 0) {
        result = 1;
    }
    return result;
}
#pragma optimize("", on)
