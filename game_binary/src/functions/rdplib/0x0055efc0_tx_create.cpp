
// 0x0055efc0 tx_create
#include "rdplib.h"   // rdplib declarations (real names, one header)
// list_create 0x00561d70 (rdplib.h)
#pragma optimize("t", on)
// 0x0055efc0
unsigned int __cdecl tx_create(connection_t* c) {
    txq_t* list1 = &c->tx_outstanding_packets;
    list1->queue_size = 0;
    list_create((list_t*)list1, 0, 0);   // 0x00561d70
    txq_t* list2 = &c->tx_virgin_packets;
    list2->queue_size = 0;
    list_create((list_t*)list2, 0, 0);   // 0x00561d70
    txq_t* list3 = &c->tx_delayed_packets;
    list3->queue_size = 0;
    list_create((list_t*)list3, 0, 0);   // 0x00561d70
    return 0;
}
#pragma optimize("s", on)
