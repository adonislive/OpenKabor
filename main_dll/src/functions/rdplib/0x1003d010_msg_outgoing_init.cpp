#include "rdplib.h"

// 0x1003d010 msg_outgoing_init (the Mac client's name) -- writes the part of the packet's header that stays the same however often the message is sent
// (number, part, stream) right after the record. size becomes the length of that part; the data follows it
void __cdecl msg_outgoing_init(msg_outgoing_t* msg)
{
    msg->size = 0;
    msg->attempts = 0;
    if (msg->options & RDP_FLAG_MSGID) {
        unsigned short net_msgid = htons(msg->msgid);
        int cursor = msg->size;
        *(unsigned short*)((char*)msg + cursor + sizeof(msg_outgoing_t)) = net_msgid;
        msg->size = msg->size + 2;
    }
    if (msg->options & RDP_FLAG_FRAGMENT) {
        unsigned short net_fragid = htons(msg->fragid);
        int cursor = msg->size;
        *(unsigned short*)((char*)msg + cursor + sizeof(msg_outgoing_t)) = net_fragid;
        msg->size = msg->size + 2;
        unsigned short net_number = htons(msg->frag_number);
        cursor = msg->size;
        *(unsigned short*)((char*)msg + cursor + sizeof(msg_outgoing_t)) = net_number;
        msg->size = msg->size + 2;
        unsigned short net_total = htons(msg->frag_total);
        cursor = msg->size;
        *(unsigned short*)((char*)msg + cursor + sizeof(msg_outgoing_t)) = net_total;
        msg->size = msg->size + 2;
    }
    if (msg->options & RDP_FLAG_SEQUENCED) {
        int currentOffset = msg->size;
        *((char*)msg + currentOffset + sizeof(msg_outgoing_t)) = msg->stream;
        msg->size = msg->size + 1;
        if (msg->options & RDP_FLAG_MSGID) {
            *((char*)msg + msg->size + sizeof(msg_outgoing_t)) = msg->stream_seqnum;
            msg->size = msg->size + 1;
        }
    }
    msg->enqueue_time = 0;
}
