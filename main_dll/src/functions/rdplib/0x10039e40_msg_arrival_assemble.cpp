#include "rdplib.h"

// 0x10039e40 msg_arrival_assemble (the Mac client's name) -- puts a packet's data into its message, after RDP_PART_SIZE bytes for each part before it;
// the first part also brings the numbers and the sender. Returns 1 when all parts are there, otherwise 0
unsigned int __cdecl msg_arrival_assemble(msg_arrival_t* msg, connection_t* c, rdp_header_t* header, char* data)
{
    if (header->frag_number == 0) {
        msg->options = header->options;
        msg->seqnum = header->seqnum;
        msg->msgid = header->msgid;
        msg->frag_total = header->frag_total;
        msg->stream = header->stream;
        msg->stream_seqnum = header->stream_seqnum;
        msg->sender = c;
    }
    msg->fragments_collected++;
    memcpy((char*)(msg + 1) + header->frag_number * RDP_PART_SIZE, data, header->data_size);
    if (header->frag_number + 1 == header->frag_total) {
        msg->size = header->frag_number * RDP_PART_SIZE + header->data_size;
    }
    return header->frag_total == msg->fragments_collected;
}
