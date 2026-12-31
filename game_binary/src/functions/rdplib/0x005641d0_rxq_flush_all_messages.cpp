
// 0x005641d0 rxq_flush_all_messages
// The same form as txq_remove_msgid 0x005646e0: the same conditional EBX/EBP pushes.
// list_remove_head 0x00561e10 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x005641d0
unsigned int __cdecl rxq_flush_all_messages(rxq_t* linkedList, connection_t* connectionId)
{
    int removedCount = 0;
    int count = linkedList->list.size;
    while (count--) {
        int* item = (int*)list_remove_head(&linkedList->list);   // 0x00561e10
        if (((msg_arrival_t*)item)->sender == connectionId) {
            removedCount++;
            fast_free(item);
        } else {
            list_add_tail(&linkedList->list, (rdp_link_t*)item);   // 0x00561dd0
        }
    }
    return removedCount;
}
#pragma optimize("", on)
