#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" unsigned short __stdcall htons(unsigned short);   // 0x0056cf84 _htons@4 (library_names.h:145; WSOCK32 linker stub)

#pragma optimize("t", on)
// 0x005647a0 msg_outgoing_init
void __cdecl msg_outgoing_init(msg_outgoing_t* msg)
{
    msg->txq_link.item = msg;
    msg->txq_link.key = 0;
    msg->size = 0;
    msg->attempts = 0;

    // the header fields go into the data area first (it follows the msg_outgoing_t), in network order. Which fields go in depends on options (0x0200 msgid, 0x0800 the three fragment shorts, 0x1000 stream and, with 0x0200, stream_seqnum), so each lands at a running cursor (size), not at a fixed record offset
    if (msg->options & 0x0200) {
        unsigned short val = htons(msg->msgid);   // 0x0056cf84
        int cursor = msg->size;
        *(unsigned short*)((char*)msg + cursor + sizeof(msg_outgoing_t)) = val;
        msg->size = msg->size + 2;
    }

    if (msg->options & 0x0800) {
        unsigned short val1 = htons(msg->fragid);   // 0x0056cf84
        int cursor = msg->size;
        *(unsigned short*)((char*)msg + cursor + sizeof(msg_outgoing_t)) = val1;
        msg->size = msg->size + 2;

        unsigned short val2 = htons(msg->frag_number);   // 0x0056cf84
        cursor = msg->size;
        *(unsigned short*)((char*)msg + cursor + sizeof(msg_outgoing_t)) = val2;
        msg->size = msg->size + 2;

        unsigned short val3 = htons(msg->frag_total);   // 0x0056cf84
        cursor = msg->size;
        *(unsigned short*)((char*)msg + cursor + sizeof(msg_outgoing_t)) = val3;
        msg->size = msg->size + 2;
    }

    if (msg->options & 0x1000) {
        int currentOffset = msg->size;
        *(char*)((char*)msg + currentOffset + sizeof(msg_outgoing_t)) = msg->stream;
        msg->size = msg->size + 1;
        if (msg->options & 0x0200) {
            *(char*)((char*)msg + msg->size + sizeof(msg_outgoing_t)) = msg->stream_seqnum;
            msg->size = msg->size + 1;
        }
    }

    msg->enqueue_time = 0;
}
#pragma optimize("", on)
