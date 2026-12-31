#include "rdplib.h"

// rdp_enqueue_arrival (0x10034d30), expanded here (our name)
static __inline void enqueue_arrival(rdp_t* rdp, msg_arrival_t* arrival)
{
    if (arrival->sender != 0 && arrival->sender->cn_closed != 0) {
        fast_free(arrival);
    } else {
        EnterCriticalSection(&rdp->message_rxq_mutex);
        msg_arrival_t* queue_head = (msg_arrival_t*)list_peek_head(&rdp->message_rxq.list);
        arrival->enqueue_time = 0;
        list_add_tail(&rdp->message_rxq.list, arrival);
        if (queue_head == 0) usemaphore_increment(&rdp->receive_semaphore);
        LeaveCriticalSection(&rdp->message_rxq_mutex);
    }
}

// 0x10034db0 rdp_handle_complete_arrival (the Mac client's name) -- a message is complete: it goes to the program (enqueue_arrival), a reliable one of a
// stream when it is its turn, the last one (FIN) when all before it have come. An unreliable one of a stream that comes too late is freed
void __cdecl rdp_handle_complete_arrival(rdp_t* rdp, connection_t* c, msg_arrival_t* arrival)
{
    short flags = arrival->options;

    if (flags & RDP_FLAG_FIN) {
        rx_save_fin_arrival(c, arrival);
    } else if (flags & RDP_FLAG_SEQUENCED) {
        if (flags & RDP_FLAG_MSGID) {
            unsigned char stream = arrival->stream;
            rx_sort_into_sequence(c, arrival);
            msg_arrival_t* next_message = rx_get_next_in_sequence(c, stream);
            while (next_message != 0) {
                enqueue_arrival(rdp, next_message);
                next_message = rx_get_next_in_sequence(c, stream);
            }
        } else {
            if (rx_in_sequence(c, arrival) != 0) enqueue_arrival(rdp, arrival);
            else fast_free(arrival);
        }
    } else {
        enqueue_arrival(rdp, arrival);
    }

    if (c->rx_fin_recvd != 0
        && c->rx_received_all_thru == c->rx_fin_msgid
        && c->rx_fin_storage != 0) {
        enqueue_arrival(rdp, rx_load_fin_arrival(c));
    }
}
