#include "rdplib.h"

// 0x100372f0 tx_destroy (the Mac client's name) -- frees every message that is still queued. A connection_close that waits for them gets 0
void __cdecl tx_destroy(connection_t* c)
{
    msg_outgoing_t* message;
    txq_t* queue;
    queue = &c->tx_delayed_packets;
    do {   // here and twice below: with the test in the head the bytes differ
        message = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (message != 0) {
            queue->queue_size -= message->size;
            fast_free(message);
        }
    } while (message != 0);
    queue = &c->tx_virgin_packets;
    do {
        message = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (message != 0) {
            queue->queue_size -= message->size;
            fast_free(message);
        }
    } while (message != 0);
    queue = &c->tx_outstanding_packets;
    do {
        message = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (message != 0) {
            queue->queue_size -= message->size;
            fast_free(message);
        }
    } while (message != 0);
    unsigned int* acked = c->tx_all_acked;
    if (acked) {
        *acked = 0;
        c->tx_all_acked = 0;
    }
    uevent_t* acked_event = c->tx_all_acked_event;
    if (acked_event) {
        uevent_signal(acked_event);
        c->tx_all_acked_event = 0;
    }
}
