#include "rdplib.h"
typedef void (__cdecl *LogMsgFn)(char* fmt, ...);   // discard_log_append without the header's throw(), which the DLL's bytes need here

// 0x100394a0 connection_parse_and_validate_arrival (the Mac client's name) -- takes a packet's header apart into header and checks it. Returns 0 when it
// is good, 1 when it is to be left out, 2 for a bad one, which also drops the connection. size is looked at only after the header has been read
unsigned int __cdecl connection_parse_and_validate_arrival(connection_t* c, unsigned short* packet, unsigned short size, rdp_header_t* header)
{
    char address[64];
    int result;
    unsigned int ackSize;
    unsigned short* cursor = packet;

    header->options = ntohs(*cursor++);
    if (((((short)header->options & RDP_FLAG_SYN) != 0 || ((short)header->options & RDP_FLAG_FIN) != 0) && ((short)header->options & RDP_FLAG_MSGID) == 0) ||
        (((short)header->options & RDP_FLAG_FRAGMENT) != 0 && ((short)header->options & RDP_FLAG_MSGID) == 0) ||
        ((short)header->options & RDP_FLAG_MULTI) != 0) {
        result = 2;
        format_sockaddr(address, &c->tx_remote_addr);
        g_rdp_stat->discarded_bad_options++;   // 0x1005aacc
        c->stat.discarded_bad_options++;
        goto drop_when_bad;
    }

    header->seqnum = ntohs(*cursor++);
    result = rx_validate_seqnum_arrival(c, header->seqnum);
    if (result != 0)
        goto drop_when_bad;
    header->ack = cursor;
    result = tx_validate_ack_arrival(c, header, &ackSize);
    if (result != 0)
        goto drop_when_bad;
    cursor = (unsigned short*)((char*)cursor + ackSize);
    if (((short)header->options & RDP_FLAG_MSGID) != 0) {
        header->msgid = *cursor++;
        header->msgid = ntohs(header->msgid);
        result = rx_validate_msgid_arrival(c, header);
        if (result != 0)
            goto drop_when_bad;
    }
    header->frag_total = 1;
    header->fragid = 0;
    header->frag_number = 0;
    if (((short)header->options & RDP_FLAG_FRAGMENT) != 0) {
        header->fragid = *cursor++;
        header->fragid = ntohs(header->fragid);
        header->frag_number = *cursor++;
        header->frag_number = ntohs(header->frag_number);
        header->frag_total = *cursor++;
        header->frag_total = ntohs(header->frag_total);
    }
    if (((short)header->options & RDP_FLAG_SEQUENCED) != 0) {
        header->stream = *(unsigned char*)cursor;
        cursor = (unsigned short*)((char*)cursor + 1);
        if (((short)header->options & RDP_FLAG_MSGID) != 0) {
            header->stream_seqnum = *(unsigned char*)cursor;
            cursor = (unsigned short*)((char*)cursor + 1);
        }
        result = rx_validate_stream_arrival(c, header);
        if (result != 0)
            goto drop_when_bad;
    }
    header->header_size = (unsigned short)((char*)cursor - (char*)packet);
    if (size < header->header_size) {
        result = 2;
        format_sockaddr(address, &c->tx_remote_addr);
        ((LogMsgFn)discard_log_append)("%s received short packet %u < %u\n", address, size, header->header_size);
        g_rdp_stat->discarded_too_short++;   // 0x1005aacc
        c->stat.discarded_too_short++;
    } else {
        header->data_size = size - header->header_size;
        if (((short)header->options & RDP_FLAG_FRAGMENT) != 0)
            result = rx_validate_fragment_arrival(c, header);
    }

drop_when_bad:
    if (result == 2 && c->tx_connected != 0)
        tx_abort_connection(c, RDP_DISCONNECT_REASON_PROTOCOL_ERROR);
    return result;
}
