
// 0x00564740 txq_get_oldest_time_sent
// list_remove_head 0x00561e10 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00564740
unsigned int __cdecl txq_get_oldest_time_sent(txq_t* packetList)
{
    txq_t* txq = packetList;
    rdp_link_t* head = txq->list.head;
    int count = txq->list.size;
    msg_outgoing_t* firstItem;
    if (head != 0) {
        firstItem = (msg_outgoing_t*)head->item;
    } else {
        firstItem = 0;
    }
    int minTime = firstItem->time_first_sent;
    while (count--) {
        int item = (int)list_remove_head(&packetList->list);   // 0x00561e10
        int t = ((msg_outgoing_t*)item)->time_first_sent;
        int diff = minTime - t;
        if (diff > 0) {
            minTime = t;
        }
        list_add_tail(&packetList->list, (rdp_link_t*)(item));   // 0x00561dd0
    }
    return minTime;
}
#pragma optimize("", on)
