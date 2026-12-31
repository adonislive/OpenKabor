#include "rdplib.h"

// 0x10035030 -- takes in a packet whose connection is known, the second half of rdp_handle_data_recv: checks its header, notes what it says, tells the
// program when the connection has been dropped, and puts its data into a message
void __cdecl rdp_handle_connection_recv(rdp_t* rdp, connection_t* c, char* packet_data, int packet_size)
{
    unsigned int is_duplicate;
    int validation_result;
    rdp_header_t packet_header;
    timeout_data event_time;
    void* first;
    msg_arrival_t* message;

    is_duplicate = 1;   // nothing is handed over, unless connection_record_arrival clears it
    validation_result = connection_parse_and_validate_arrival(c, (unsigned short*)packet_data, packet_size, &packet_header);
    time_get_ms();
    if (validation_result != 0) {
        short options = packet_header.options;
        if ((options & RDP_FLAG_SYN) != 0) {
            g_rdp_stat->bad_connection_attempts++;   // 0x1005aacc
        }
    } else {
        connection_record_arrival(c, &packet_header, &is_duplicate);
        if (is_duplicate != 0) {
            rdp->duplicate_bytes_recvd += packet_size + IP_UDP_HEADER_SIZE;
        }
    }
    if (c->tx_connected == 0 && c->tx_enqueued_disconnect_msg == 0) {
        message = (msg_arrival_t*)fast_malloc(sizeof(msg_arrival_t));
        msg_arrival_init_disconnect_msg(message, c);
        if (message->sender != 0 && message->sender->cn_closed != 0) {
            fast_free(message);
        } else {
            EnterCriticalSection(&rdp->message_rxq_mutex);
            first = list_peek_head(&rdp->message_rxq.list);
            message->enqueue_time = 0;
            list_add_tail(&rdp->message_rxq.list, message);
            if (first == 0) usemaphore_increment(&rdp->receive_semaphore);
            LeaveCriticalSection(&rdp->message_rxq_mutex);
        }
        c->tx_enqueued_disconnect_msg = 1;
    }
    {
        rdp_t* owner = c->cn_rdp;
        connection_recalc_event_timeout(c, &event_time);
        EnterCriticalSection(&owner->conn_eventq.lock);
        timeout_data* conn_time = &c->cn_event_time;
        if (memcmp(conn_time, &event_time, 8) != 0) {
            timeout_data new_time = event_time;
            *conn_time = new_time;
            pqueue_resort_by_link(&owner->conn_eventq.q, &c->cn_event_queue_link);
            pqueue_peek_head(&owner->conn_eventq.q);
        }
        LeaveCriticalSection(&owner->conn_eventq.lock);
    }
    if (c->tx_connected == 0) {
        g_rdp_stat->packets_received_after_disconnect++;   // 0x1005aacc
    } else if (c->cn_closed != 0) {
        g_rdp_stat->packets_received_after_close++;   // 0x1005aacc
    } else {
        short options = packet_header.options;
        if ((packet_header.options & RDP_FLAG_SYSTEM) == 0 && is_duplicate == 0 && validation_result == 0) {
            char* data = packet_data + packet_header.header_size;
            if (packet_header.data_size != 0 || (options & RDP_FLAG_FIN) != 0) {
                msg_arrival_t* assembled = rx_assemble(c, &packet_header, data);
                if (assembled != 0) rdp_handle_complete_arrival(rdp, c, assembled);
            }
        }
    }
}