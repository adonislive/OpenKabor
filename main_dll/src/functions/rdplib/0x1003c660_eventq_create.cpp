#include "rdplib.h"

// 0x1003c660 eventq_create (the Mac client's name) -- makes an empty queue of connections. size isn't used. Returns 0, or 1 without memory
unsigned int __cdecl eventq_create(eventq_t* eventq, unsigned int size)
{
    InitializeCriticalSection(&eventq->lock);
    return pqueue_create(&eventq->q, 1, ascending_timeout_data_cmp);
}
