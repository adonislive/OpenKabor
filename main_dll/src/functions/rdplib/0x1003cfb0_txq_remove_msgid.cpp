#include "rdplib.h"

// 0x1003cfb0 txq_remove_msgid (the Mac client's name) -- takes the message with this number out of a queue. Returns it, or 0. All others are taken
// off and put back in the same order
msg_outgoing_t* __cdecl txq_remove_msgid(txq_t* queue, unsigned short msgid)
{
    msg_outgoing_t* found = 0;
    int count = queue->list.size;
    while (count--) {
        msg_outgoing_t* packet = (msg_outgoing_t*)list_remove_head(&queue->list);
        if (packet->msgid == msgid) {
            queue->queue_size -= packet->size;
            found = packet;
        } else {
            list_add_tail(&queue->list, packet);
        }
    }
    return found;
}
