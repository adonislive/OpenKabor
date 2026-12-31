// COMPILE_FLAGS: /Og /Oy
// list_remove_head 0x00561e10 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// uevent_signal 0x005641a0 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x00560630
void __cdecl tx_received_stopped(connection_t* conn) {
    connection_t* c = conn;
    unsigned int* ptr = c->tx_all_acked;
    if (ptr) {
        *ptr = 1;
        c->tx_all_acked = 0;
    }
    uevent_t* handle = c->tx_all_acked_event;
    if (handle) {
        uevent_signal(handle);   // 0x005641a0
        c->tx_all_acked_event = 0;
    }
    int node;
    txq_t* list;
    list = &c->tx_delayed_packets;
    while (1) {
        node = (int)list_remove_head((list_t*)(list));   // 0x00561e10
        if (!node) break;
        list->queue_size -= ((msg_outgoing_t*)node)->size;
        fast_free((void*)(node));
    }
    list = &c->tx_virgin_packets;
    while (1) {
        node = (int)list_remove_head((list_t*)(list));   // 0x00561e10
        if (!node) break;
        list->queue_size -= ((msg_outgoing_t*)node)->size;
        fast_free((void*)(node));
    }
    list = &c->tx_outstanding_packets;
    while (1) {
        node = (int)list_remove_head((list_t*)(list));   // 0x00561e10
        if (!node) break;
        list->queue_size -= ((msg_outgoing_t*)node)->size;
        fast_free((void*)(node));
    }
    c->tx_stopped = 1;
}
