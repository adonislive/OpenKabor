#include "rdplib.h"

// 0x1003d0d0 rxq_flush_all_messages (the Mac client's name) -- frees every message in the queue that came from connection c. Returns how many
unsigned int __cdecl rxq_flush_all_messages(rxq_t* rxq, connection_t* c)
{
    int removedCount = 0;
    int count = rxq->list.size;
    while (count--) {
        msg_arrival_t* message = (msg_arrival_t*)list_remove_head(&rxq->list);
        if (message->sender == c) {
            removedCount++;
            fast_free(message);
        } else {
            list_add_tail(&rxq->list, message);
        }
    }
    return removedCount;
}
