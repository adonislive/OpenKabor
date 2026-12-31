#include <stdlib.h>
#include <string.h>
#include "rdplib.h"

// rdp_unlock (0x10034cd0), expanded here (our name)
static __inline void unlock_connection(connection_t* c)
{
    rdp_t* owner = c->cn_rdp;
    LeaveCriticalSection(&c->cn_lock);
    c = connhash_subref(&owner->addr_map, c);
    if (c != 0) {
        EnterCriticalSection(&owner->conn_eventq.lock);
        pqueue_remove_by_link(&owner->conn_eventq.q, &c->cn_event_queue_link);
        LeaveCriticalSection(&owner->conn_eventq.lock);
        connection_destroy(c);
        free(c);
    }
}

// Does what is due for one connection and lets go of it (our name)
static __inline void ServiceConnection(rdp_t* domain, connection_t* conn, unsigned int last_process_time_ms, timeout_data* event_time)
{
    connection_event_process(conn, last_process_time_ms, event_time);
    if (connection_linger_expired(conn) != 0) {
        connhash_subref(&domain->addr_map, conn);
    } else {
        if (conn->tx_connected == 0 && conn->tx_enqueued_disconnect_msg == 0) {
            msg_arrival_t* message = (msg_arrival_t*)fast_malloc(sizeof(msg_arrival_t));
            msg_arrival_init_disconnect_msg(message, conn);
            if (message->sender == 0 || message->sender->cn_closed == 0) {
                EnterCriticalSection(&domain->message_rxq_mutex);
                list_t* queue = &domain->message_rxq.list;
                void* first = list_peek_head(queue);
                message->enqueue_time = 0;
                list_add_tail(queue, message);
                if (first == 0)
                    usemaphore_increment(&domain->receive_semaphore);
                LeaveCriticalSection(&domain->message_rxq_mutex);
            } else {
                fast_free(message);
            }
            conn->tx_enqueued_disconnect_msg = 1;
        }
        EnterCriticalSection(&domain->conn_eventq.lock);
        if (memcmp(&conn->cn_event_time, event_time, 8) != 0) {
            conn->cn_event_time = *event_time;
            pqueue_resort_by_link(&domain->conn_eventq.q, &conn->cn_event_queue_link);
        }
        LeaveCriticalSection(&domain->conn_eventq.lock);
    }
    unlock_connection(conn);
}

// Takes in every frame that the serial line has (our name)
static __inline void DrainPending(rdp_t* domain)
{
    int size;
    sockaddr_com addr;
    char data[RDP_RECEIVE_SIZE];
    do {
        size = serial_recv_from(&domain->serial, data, sizeof(data), &addr);
        rdp_handle_data_recv(domain, data, size, (sockaddr*)&addr);
    } while (size != -1);
}

// 0x10035d30 rdp_io_thread (the Mac client's name) -- the network thread: waits for the sockets and the serial line, takes in what comes and does what is
// due for each connection, until rdp_destroy stops it; then it frees the domain. Mistake of the DLL: usend can send more than RDP_RECEIVE_SIZE bytes: a
// part of RDP_PART_SIZE bytes with its CRC and more than 6 bytes of ack mask (4 in the first part of a stream's message). recvfrom returns -1 for such a
// packet, and it is lost until it is sent again
void __cdecl rdp_io_thread(void* data)
{
    rdp_t* domain = (rdp_t*)data;
    fd_set socket_set;
    timeval timeout_value;
    timeval* current_timeout;
    timeout_data event_time;
    sockaddr conn_id;
    sockaddr sender_addr;
    char packet_buffer[RDP_RECEIVE_SIZE];
    int addr_len;
    int size;
    int select_result;
    int timeout_ms;
    unsigned int last_process_time_ms;
    unsigned int now;
    int max_socket;

    last_process_time_ms = time_get_ms();
    now = time_get_ms();
    max_socket = 1;
    if (domain->udp_socket + 1 > max_socket) max_socket = domain->udp_socket + 1;
    if (domain->icmp_socket + 1 > max_socket) max_socket = domain->icmp_socket + 1;
    if (domain->ipx_socket + 1 > max_socket) max_socket = domain->ipx_socket + 1;

    // rdp is the same pointer as domain, set again for every pass. With one name for both, the compiler shares the queue's address
    // between the wait below and the event loop and keeps it in edi, which the DLL doesn't.
    for (rdp_t* rdp = domain; rdp->io_thread_running != 0; rdp = domain) {
        socket_set.fd_count = 0;
        if (domain->udp_socket != -1) {
            socket_set.fd_array[0] = domain->udp_socket;
            socket_set.fd_count = 1;
        }
        if (domain->ipx_socket != -1 && socket_set.fd_count < FD_SETSIZE) {
            socket_set.fd_array[socket_set.fd_count] = domain->ipx_socket;
            socket_set.fd_count++;
        }
        if (domain->icmp_socket != -1 && socket_set.fd_count < FD_SETSIZE) {
            socket_set.fd_array[socket_set.fd_count] = domain->icmp_socket;
            socket_set.fd_count++;
        }

        EnterCriticalSection(&rdp->conn_eventq.lock);
        current_timeout = eventq_get_event_timeout(&rdp->conn_eventq, &timeout_value);
        if (current_timeout != 0)
            timeout_ms = current_timeout->tv_usec / 1000 + current_timeout->tv_sec * 1000;
        else
            timeout_ms = -1;
        rdp->wake_sent = 0;
        LeaveCriticalSection(&rdp->conn_eventq.lock);

        if (domain->serial.file != (void*)-1) {   // a serial port is open
            int wait = serial_get_time_next_recv(&domain->serial) - time_get_ms();
            wait = wait > 0 ? wait * 1000 : 0;
            if (current_timeout == 0 || current_timeout->tv_usec > wait || current_timeout->tv_sec != 0) {
                current_timeout = &timeout_value;
                timeout_value.tv_sec = 0;
                timeout_value.tv_usec = wait;
                timeout_ms = wait / 1000;
            }
        }

        if (domain->serial.file != (void*)-1 && domain->ipx_socket == -1 && domain->udp_socket == -1) {
            sleep_ms(timeout_ms);   // Mistake of the DLL: select_result isn't set here; no effect, nothing opens a serial port
        } else if (current_timeout != 0 && current_timeout->tv_usec == 0 && current_timeout->tv_sec == 0) {
            unsigned int elapsed = time_get_ms() - last_process_time_ms;
            if (elapsed < 4)
                sleep_ms(4 - elapsed);
            select_result = 2;
        } else if (domain->ipx_socket == -1 && domain->udp_socket == -1) {
            select_result = 0;
            sleep_ms(100);
        } else {
            select_result = select(max_socket, &socket_set, 0, 0, current_timeout);
        }

        now = time_get_ms();
        if (domain->serial.file != (void*)-1) {
            if ((int)(time_get_ms() - serial_get_time_next_recv(&domain->serial)) > 0) {
                DrainPending(domain);
                serial_set_time_next_recv(&domain->serial, time_get_ms() + 100);
            }
        }

        if (select_result > 0) {
            if (domain->udp_socket != -1 && __WSAFDIsSet(domain->udp_socket, &socket_set)) {
                do {
                    addr_len = sizeof(sender_addr);
                    size = recvfrom(domain->udp_socket, packet_buffer, sizeof(packet_buffer), 0, &sender_addr, &addr_len);
                    if (rdp_handle_data_recv(domain, packet_buffer, size, &sender_addr) != 0) break;
                } while (size != -1);
            }
            if (domain->ipx_socket != -1 && __WSAFDIsSet(domain->ipx_socket, &socket_set)) {
                do {
                    memset(&sender_addr, 0, sizeof(sender_addr));
                    addr_len = sizeof(sender_addr);
                    size = recvfrom(domain->ipx_socket, packet_buffer, sizeof(packet_buffer), 0, &sender_addr, &addr_len);
                    if (rdp_handle_data_recv(domain, packet_buffer, size, &sender_addr) != 0) break;
                } while (size != -1);
            }
            if (domain->icmp_socket != -1 && __WSAFDIsSet(domain->icmp_socket, &socket_set)) {
                do {
                    addr_len = sizeof(sender_addr);
                    memset(&sender_addr, 0, sizeof(sender_addr));
                    size = recvfrom(domain->icmp_socket, packet_buffer, sizeof(packet_buffer), 0, &sender_addr, &addr_len);
                    rdp_handle_icmp_recv(domain, packet_buffer, size, (sockaddr_in*)&sender_addr);
                } while (size != -1);
            }
        } else {
            g_rdp_stat->retx_timeouts += 1;   // 0x1005aacc  select timed out
        }

        now = time_get_ms();
        unsigned int elapsed = now - domain->last_sample;
        if (elapsed > 1000) {
            domain->bytes_per_second = domain->bytes_recvd * 1000 / elapsed;
            domain->duplicate_bytes_per_second = domain->duplicate_bytes_recvd * 1000 / elapsed;
            domain->bytes_recvd = 0;
            domain->duplicate_bytes_recvd = 0;
            domain->last_sample = now;
        }
        last_process_time_ms = time_get_ms();

        connection_t* due;
        do {
            EnterCriticalSection(&domain->conn_eventq.lock);
            due = (connection_t*)pqueue_peek_head(&domain->conn_eventq.q);
            if (due == 0 || due->cn_event_time.infinite != 0 || (int)(last_process_time_ms - due->cn_event_time.time) < 0)
                due = 0;
            else
                conn_id = due->tx_remote_addr;
            LeaveCriticalSection(&domain->conn_eventq.lock);
            if (due != 0) {
                connection_t* c = connhash_lock(&domain->addr_map, &conn_id);
                if (c != 0)
                    ServiceConnection(domain, c, last_process_time_ms, &event_time);
            }
        } while (due != 0);
    }
    rdp_destroy_internal(domain);
}
