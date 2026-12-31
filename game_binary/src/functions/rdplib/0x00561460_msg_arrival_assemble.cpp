
// 0x00561460 msg_arrival_assemble
// Assembles message fragments into a reassembly buffer. Returns 1 if all fragments received.
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int count);
#pragma intrinsic(memcpy)

#pragma optimize("t", on)
// 0x00561460
unsigned int __cdecl msg_arrival_assemble(msg_arrival_t* buf, connection_t* conn_id, rdp_header_t* hdr, char* data)
{
    if (hdr->frag_number == 0) {
        buf->options = hdr->options;
        buf->seqnum = hdr->seqnum;
        buf->msgid = hdr->msgid;
        buf->frag_total = hdr->frag_total;
        buf->stream = hdr->stream;
        buf->stream_seqnum = hdr->stream_seqnum;
        buf->sender = conn_id;
    }
    buf->fragments_collected++;
    memcpy((char*)(buf + 1) + hdr->frag_number * 0x200, data, hdr->data_size);   // the data follows the msg_arrival_t, 0x200 bytes a fragment
    if (hdr->frag_number + 1 == hdr->frag_total) {
        buf->size = hdr->frag_number * 0x200 + hdr->data_size;
    }
    return hdr->frag_total == buf->fragments_collected;
}
