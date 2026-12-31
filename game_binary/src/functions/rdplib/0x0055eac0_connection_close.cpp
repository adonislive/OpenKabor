// 0x0055eac0 connection_close
// __cdecl, 4 args (conn, timeout_ms, statusOut, eventOut)

#include "rdplib.h"   // rdplib declarations (real names, one header)
typedef struct _RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

// connhash_lock 0x00561ab0 (rdplib.h)
// rxq_flush_all_messages 0x005641d0 (rdplib.h)
// usemaphore_decrement 0x00561d00 (rdplib.h)
// rdp_connection_mark_for_delete 0x0055de70 (rdplib.h)
// rx_flush_input_buffers 0x00562250 (rdplib.h)
// tx_send_fin 0x0055fb50 (rdplib.h)
// rdp_resort 0x0055ba20 (rdplib.h)
// uevent_signal 0x005641a0 (rdplib.h)
// rdp_unlock 0x0055bb30 (rdplib.h)

#pragma optimize("t", on)
// 0x0055eac0
unsigned int __cdecl connection_close(connection_t* conn, unsigned int timeout_ms, unsigned int* statusOut, uevent_t* eventOut)
{
    if (conn == 0) return 6;

    connection_t* c = conn;
    connhash_lock(&c->cn_rdp->addr_map, (void*)&c->tx_remote_addr);   // 0x00561ab0
    rdp_t* mgr = c->cn_rdp;
    EnterCriticalSection((CRITICAL_SECTION*)&mgr->message_rxq_mutex);

    int first;   // the queue's first message, before the flush
    if (mgr->message_rxq.list.head != 0) {
        first = (int)mgr->message_rxq.list.head->item;
    } else {
        first = 0;
    }

    rxq_flush_all_messages(&mgr->message_rxq, conn);   // 0x005641d0

    if (first != 0) {
        rdp_link_t* head = mgr->message_rxq.list.head;
        if (head == 0 || head->item == 0) {
            usemaphore_decrement(&mgr->receive_semaphore, 0);   // 0x00561d00
        }
    }

    LeaveCriticalSection((CRITICAL_SECTION*)&mgr->message_rxq_mutex);
    EnterCriticalSection((CRITICAL_SECTION*)&mgr->external_rxq_mutex);
    rxq_flush_all_messages(&mgr->external_rxq, conn);   // 0x005641d0
    LeaveCriticalSection((CRITICAL_SECTION*)&mgr->external_rxq_mutex);

    int active = c->tx_connected;
    int has_pending = 1;
    if ((active != 0 && c->tx_stopped != 0) ||
        (c->tx_fin_acked != 0 &&
         c->tx_fin_msgid == c->tx_acked_thru)) {
        if (statusOut) *statusOut = 1;
        has_pending = 0;
    } else if (active == 0) {
        if (statusOut) *statusOut = 0;
        has_pending = 0;
    }

    if (timeout_ms == 0) {
        if (has_pending) {
            if (statusOut) *statusOut = 0;
            has_pending = 0;
        }
        rdp_connection_mark_for_delete(mgr, conn);   // 0x0055de70
    } else {
        int eventSlot = 0;
        int statusSlot = 0;
        if (has_pending) {
            eventSlot = (int)eventOut;
            statusSlot = (int)statusOut;
        }
        rx_flush_input_buffers(conn);   // 0x00562250
        c->cn_closed = 1;
        unsigned int now = time_get_ms() /* 0x00562fe0 */;
        c->tx_all_acked_event = (uevent_t*)eventSlot;
        c->cn_delete_time = now + timeout_ms;
        c->tx_all_acked = (unsigned int*)statusSlot;
        tx_send_fin(conn);   // 0x0055fb50
        rdp_resort(conn, 1);   // 0x0055ba20
    }

    {
        int* args = (int*)&timeout_ms;   // label: args[2] is eventOut, read through timeout_ms's address as the original does (reading eventOut by name changes the registers)
        if (has_pending == 0 && args[2] != 0) {
            uevent_signal((uevent_t*)(args[2]));   // 0x005641a0
        }
    }
    rdp_unlock(conn);   // 0x0055bb30
    return 0;
}
