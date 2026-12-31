#include "rdplib.h"

// 0x10038910 tx_received_stopped (the Mac client's name) -- the other side has closed: what is still to be sent is freed and counts as arrived, so a
// connection_close that waits gets 1
void __cdecl tx_received_stopped(connection_t* conn)
{
    unsigned int* acked = conn->tx_all_acked;
    if (acked) {
        *acked = 1;
        conn->tx_all_acked = 0;
    }
    uevent_t* acked_event = conn->tx_all_acked_event;
    if (acked_event) {
        uevent_signal(acked_event);
        conn->tx_all_acked_event = 0;
    }
    msg_outgoing_t* message;
    txq_t* queue;
    queue = &conn->tx_delayed_packets;
    do {   // here and twice below: with the test in the head the bytes differ
        message = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (message != 0) {
            queue->queue_size -= message->size;
            fast_free(message);
        }
    } while (message != 0);
    queue = &conn->tx_virgin_packets;
    do {
        message = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (message != 0) {
            queue->queue_size -= message->size;
            fast_free(message);
        }
    } while (message != 0);
    queue = &conn->tx_outstanding_packets;
    do {
        message = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (message != 0) {
            queue->queue_size -= message->size;
            fast_free(message);
        }
    } while (message != 0);
    conn->tx_stopped = 1;
}
