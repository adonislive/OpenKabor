// 0x0055bb90 rdp_handle_complete_arrival. Source shape: the trailer result is REASSIGNED INTO message_data.
// Original 0055bdbb is `MOV ESI,EAX` -- the pending message reuses msg's register ESI.
// A separate `int q` local is a 5th value needing a callee-saved reg (it spans 5 calls), so that
// source makes 5 tns compete for {EBX,EBP,ESI,EDI} and the lock outranks the cs formal.
// Reassigning the msg parameter keeps the count at 4 and makes msg a non-formal, so the rank
// order becomes msg > cs > lock > prev == ESI, EDI, EBX, EBP. Costs zero bytes.
// rx_save_fin_arrival 0x00562c60 (rdplib.h)
// rx_sort_into_sequence 0x00562ac0 (rdplib.h)
// rx_get_next_in_sequence 0x00562af0 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// msg_arrival_prepare_for_rxq 0x00561450 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)
// usemaphore_increment 0x00561d30 (rdplib.h)
// rx_in_sequence 0x00562b50 (rdplib.h)
// rx_load_fin_arrival 0x00562c40 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*); // 0x005e3138 EnterCriticalSection
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*); // 0x005e313c LeaveCriticalSection

// ENQUEUE: the message onto rdp_t::message_rxq; the semaphore is raised only when the queue was empty
#define ENQUEUE(MSG) \
    msg_arrival_prepare_for_rxq((msg_arrival_t*)(MSG)); /* 0x00561450 */ \
    EnterCriticalSection(&connection_state->message_rxq_mutex); /* 0x005e3138 */ \
    { rdp_link_t* _node = connection_state->message_rxq.list.head; \
      int _prev = _node ? (int)_node->item : 0; \
      ((msg_arrival_t*)(MSG))->enqueue_time = 0; \
      list_add_tail((list_t*)&connection_state->message_rxq, (rdp_link_t*)((int)(MSG))); /* 0x00561dd0 */ \
      if (_prev == 0) usemaphore_increment(&connection_state->receive_semaphore); /* 0x00561d30 */ \
      LeaveCriticalSection(&connection_state->message_rxq_mutex); } // 0x005e313c

#pragma optimize("t", on)
// 0x0055bb90
void __cdecl rdp_handle_complete_arrival(rdp_t* cs_param, connection_t* connection_handle, msg_arrival_t* message_data)
{
    rdp_t** csp = &cs_param;
    short flags = (short)message_data->options;
    rdp_t* connection_state = *csp;

    if (flags & 0x4000) {
        rx_save_fin_arrival(connection_handle, message_data);   // 0x00562c60
    } else if (flags & 0x1000) {
        if (flags & 0x200) {
            msg_arrival_t* original_message = message_data;
            *(unsigned char*)&message_data = message_data->stream;   // the parameter's low byte now holds the stream
            rx_sort_into_sequence(connection_handle, original_message);   // 0x00562ac0
            int m = (int)rx_get_next_in_sequence(connection_handle, (unsigned char)(int)((int)message_data));   // 0x00562af0
            while (m != 0) {
                if (((msg_arrival_t*)m)->sender != 0 && ((msg_arrival_t*)m)->sender->cn_closed != 0) {
                    fast_free((void*)(m));
                } else {
                    ENQUEUE(m);
                }
                m = (int)rx_get_next_in_sequence(connection_handle, (unsigned char)(int)((int)message_data));   // 0x00562af0
            }
        } else {
            int v = rx_in_sequence(connection_handle, message_data);   // 0x00562b50
            if (v == 0) goto vfree;
            if (message_data->sender != 0 && message_data->sender->cn_closed != 0) {
            vfree:
                fast_free((void*)((int)message_data));
            } else {
                ENQUEUE((int)message_data);
            }
        }
    } else {
        if (message_data->sender != 0 && message_data->sender->cn_closed != 0) {
            fast_free((void*)((int)message_data));
        } else {
            ENQUEUE((int)message_data);
        }
    }

    if ((short)connection_handle->rx_fin_recvd != 0
        && (short)connection_handle->rx_received_all_thru == (short)connection_handle->rx_fin_msgid
        && connection_handle->rx_fin_storage != 0) {
        message_data = rx_load_fin_arrival(connection_handle);   // 0x00562c40
        if (message_data->sender != 0 && message_data->sender->cn_closed != 0) {
            fast_free((void*)((int)message_data));
            return;
        }
        ENQUEUE((int)message_data);
    }
}
