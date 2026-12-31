#include "rdplib.h"

// 0x10039c30 connection_close (the Mac client's name) -- closes the connection and throws away the messages that the program hasn't taken. timeout_ms
// 0: it is gone at once; otherwise the FIN is sent and it stays for that time. status gets 1 when the other side has closed, 0 when the connection
// ends first; tx_handle_ack's mistake is why the FIN's ack doesn't count. event is set when status is known. Returns 0, or 6 without a connection
unsigned int __cdecl connection_close(connection_t* c, unsigned int timeout_ms, unsigned int* status, uevent_t* event)
{
    if (c == 0)
        return 6;

    connhash_lock(&c->cn_rdp->addr_map, &c->tx_remote_addr);
    rdp_t* rdp = c->cn_rdp;

    EnterCriticalSection(&rdp->message_rxq_mutex);
    int waiting = list_peek_head(&rdp->message_rxq.list) != 0;   // a message was there before the flush
    rxq_flush_all_messages(&rdp->message_rxq, c);
    if (waiting && list_peek_head(&rdp->message_rxq.list) == 0)
        usemaphore_decrement(&rdp->receive_semaphore, 0);
    LeaveCriticalSection(&rdp->message_rxq_mutex);

    EnterCriticalSection(&rdp->external_rxq_mutex);
    rxq_flush_all_messages(&rdp->external_rxq, c);
    LeaveCriticalSection(&rdp->external_rxq_mutex);

    EnterCriticalSection(&rdp->open_count_mutex);
    rdp->open_count--;
    LeaveCriticalSection(&rdp->open_count_mutex);

    int pending = 1;
    if ((c->tx_connected != 0 && c->tx_stopped != 0) ||
        (c->tx_fin_acked != 0 && c->tx_fin_msgid == c->tx_acked_thru)) {
        if (status)
            *status = 1;
        pending = 0;
    } else if (c->tx_connected == 0) {
        if (status)
            *status = 0;
        pending = 0;
    }

    if (timeout_ms == 0) {
        if (pending) {
            if (status)
                *status = 0;
            pending = 0;
        }
        rdp_connection_mark_for_delete(rdp, c);
    } else {
        uevent_t* acked_event = 0;
        unsigned int* acked = 0;
        if (pending) {
            acked_event = event;
            acked = status;
        }
        rx_flush_input_buffers(c);
        c->cn_closed = 1;
        unsigned int now = time_get_ms();
        c->tx_all_acked_event = acked_event;
        c->cn_delete_time = now + timeout_ms;
        c->tx_all_acked = acked;
        tx_send_fin(c);
        rdp_resort(c, 1);
    }
    if (pending == 0 && event != 0)
        uevent_signal(event);
    rdp_unlock(c);
    return 0;
}
