
// 0x00562ac0 rx_sort_into_sequence
// msg_arrival_prepare_for_sequencer 0x00561440 (rdplib.h)
// list_insert 0x00561e50 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00562ac0
void __cdecl rx_sort_into_sequence(connection_t* c, msg_arrival_t* message_data)
{
    msg_arrival_prepare_for_sequencer(message_data);   // 0x00561440
    unsigned int idx = message_data->stream;
    list_insert(&c->rx_sequencer[idx].list, &message_data->rxq_link);   // 0x00561e50
}
