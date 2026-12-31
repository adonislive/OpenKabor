#include "rdplib.h"
#include <string.h>

// 0x10036f10 rdp_receive (the Mac client's name) -- returns the next message for the program, which frees it with fast_free. Waits up to timeout_ms: 0
// not at all, 0xffffffff forever. Returns 0 when there is none
msg_arrival_t* __cdecl rdp_receive(rdp_t* rdp, unsigned int timeout_ms)
{
    msg_arrival_t* message = 0;
    unsigned int remaining_timeout = timeout_ms;
    unsigned int timeout_deadline;
    sockaddr_com sender_addr;
    unsigned int packet_buffer[RDP_RECEIVE_SIZE / 4];

    if (rdp != 0) {
        EnterCriticalSection(&rdp->external_rxq_mutex);
        message = (msg_arrival_t*)list_remove_head(&rdp->external_rxq.list);
        LeaveCriticalSection(&rdp->external_rxq_mutex);
        if (message == 0) {
            if (timeout_ms != 0 && timeout_ms != 0xffffffff)
                timeout_deadline = time_get_ms() + timeout_ms;
            do {
                if (rdp->serial.file != (void*)-1) {
                    int size;
                    do {
                        size = serial_recv_from(&rdp->serial, (char*)packet_buffer, sizeof(packet_buffer), &sender_addr);
                        rdp_handle_data_recv(rdp, (char*)packet_buffer, size, (sockaddr*)&sender_addr);
                    } while (size != -1);
                    serial_set_time_next_recv(&rdp->serial, time_get_ms() + 100);
                }
                if (!usemaphore_decrement(&rdp->receive_semaphore, remaining_timeout))
                    break;
                EnterCriticalSection(&rdp->message_rxq_mutex);
                EnterCriticalSection(&rdp->external_rxq_mutex);
                {
                    rxq_t* src = &rdp->message_rxq;     // all of rdp_io_thread's queue goes over to the program's
                    rdp->external_rxq = *src;
                    memset(src, 0, sizeof(rxq_t));
                }
                message = (msg_arrival_t*)list_remove_head(&rdp->external_rxq.list);
                LeaveCriticalSection(&rdp->external_rxq_mutex);
                LeaveCriticalSection(&rdp->message_rxq_mutex);
                if (message != 0 || timeout_ms == 0)
                    break;
                if (timeout_ms != 0xffffffff)
                    remaining_timeout = timeout_deadline - time_get_ms();
            } while (timeout_ms == 0xffffffff || (int)remaining_timeout > 0);
        }
    }
    return message;
}
