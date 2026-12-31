
// 0x005646e0 txq_remove_msgid
// list_remove_head 0x00561e10 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x005646e0
msg_outgoing_t* __cdecl txq_remove_msgid(txq_t* packetList, unsigned short sequence)
{
    txq_t* txq = packetList;
    msg_outgoing_t* found = 0;
    int count = txq->list.size;
    while (count--) {
        msg_outgoing_t* packet = (msg_outgoing_t*)list_remove_head(&packetList->list);   // 0x00561e10
        if ((short)packet->msgid == (short)sequence) {
            txq->queue_size -= packet->size;
            found = packet;
        } else {
            list_add_tail(&packetList->list, (rdp_link_t*)packet);   // 0x00561dd0
        }
    }
    return found;
}
#pragma optimize("", on)
