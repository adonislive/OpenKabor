#include "rdplib.h"

// 0x10034d30 rdp_enqueue_arrival (the Mac client's name) -- puts a message into the queue for the program (rdp_receive), or frees it when the program
// has closed its connection
void __cdecl rdp_enqueue_arrival(rdp_t* rdp, msg_arrival_t* arrival)
{
    if (arrival->sender != 0 && arrival->sender->cn_closed != 0) {
        fast_free(arrival);
    } else {
        EnterCriticalSection(&rdp->message_rxq_mutex);
        msg_arrival_t* queue_head = (msg_arrival_t*)list_peek_head(&rdp->message_rxq.list);
        arrival->enqueue_time = 0;
        list_add_tail(&rdp->message_rxq.list, arrival);
        if (queue_head == 0) {
            usemaphore_increment(&rdp->receive_semaphore);
        }
        LeaveCriticalSection(&rdp->message_rxq_mutex);
    }
}