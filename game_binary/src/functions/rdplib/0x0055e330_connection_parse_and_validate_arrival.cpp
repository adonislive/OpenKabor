#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x0055e330 connection_parse_and_validate_arrival
// Source shape: the tail's existing branch gets
// `return result;` in BOTH arms. Cross-jumped into the one shared epilogue, so
// zero emitted bytes, but two IL uses instead of one.

extern "C" {
    unsigned short __stdcall ntohs(unsigned short);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub)

    // tx_validate_ack_arrival 0x0055f280 (rdplib.h)
    // rx_validate_msgid_arrival 0x00562580 (rdplib.h)
    // rx_validate_stream_arrival 0x00562800 (rdplib.h)

    // discard_log_append 0x00563000 (rdplib.h)
    // rx_validate_fragment_arrival 0x00562680 (rdplib.h)
    // tx_abort_connection 0x005603b0 (rdplib.h)
    __declspec(selectany) rdp_stat* g_0x00627604 = (rdp_stat*)rdp_stat_struct;   // g_rdp_stat: points at rdp_stat_struct, 0x0080a740 (was the raw 0x80a740: it keeps the common referenced)
}
// rx_validate_seqnum_arrival 0x005624b0 (rdplib.h)
// format_sockaddr 0x0055db20 (rdplib.h)

#pragma optimize("gty", on)
// 0x0055e330
unsigned int __cdecl connection_parse_and_validate_arrival(connection_t* connectionPtr, unsigned short* packetData, unsigned short packetSize, rdp_header_t* pkt)
{
    char addressString[64];
    int result;
    int headerDataSize;
    unsigned short* p = packetData;

    pkt->options = ntohs(*p++);   // 0x0056cf66

    if (((((short)pkt->options & 0x2000) != 0) || (((short)pkt->options & 0x4000) != 0)) && (((short)pkt->options & 0x200) == 0)
        || ((((short)pkt->options & 0x800) != 0) && (((short)pkt->options & 0x200) == 0)) || (((short)pkt->options & 0x100) != 0))
    {
        result = 2;
        format_sockaddr(addressString, (short*)&connectionPtr->tx_remote_addr);   // 0x0055db20
        {
            rdp_stat* stats = g_rdp_stat;
            unsigned __int64* counter = &stats->discarded_bad_options;
            (*counter)++;
        }
        connectionPtr->stat.discarded_bad_options++;
        goto LAB_55c;
    }

    pkt->seqnum = ntohs(*p++);   // 0x0056cf66
    result = rx_validate_seqnum_arrival(connectionPtr, pkt->seqnum);   // 0x005624b0
    if (result != 0) goto LAB_55c;
    pkt->ack = p;
    result = ((int)tx_validate_ack_arrival((char*)(connectionPtr), pkt, (unsigned int*)(&headerDataSize)));   // 0x0055f280
    if (result != 0) goto LAB_55c;
    p = (unsigned short*)((char*)p + headerDataSize);
    if (((short)pkt->options & 0x200) != 0) {
        pkt->msgid = *p++;
        pkt->msgid = ntohs(pkt->msgid);   // 0x0056cf66
        result = rx_validate_msgid_arrival(connectionPtr, pkt);   // 0x00562580
        if (result != 0) goto LAB_55c;
    }
    pkt->frag_total = 1;
    pkt->fragid = 0;
    pkt->frag_number = 0;
    if (((short)pkt->options & 0x800) != 0) {
        pkt->fragid = *p++;
        pkt->fragid = ntohs(pkt->fragid);   // 0x0056cf66
        pkt->frag_number = *p++;
        pkt->frag_number = ntohs(pkt->frag_number);   // 0x0056cf66
        pkt->frag_total = *p++;
        pkt->frag_total = ntohs(pkt->frag_total);   // 0x0056cf66
    }
    if (((short)pkt->options & 0x1000) != 0) {
        pkt->stream = *(unsigned char*)p;
        p = (unsigned short*)((char*)p + 1);
        if (((short)pkt->options & 0x200) != 0) {
            pkt->stream_seqnum = *(unsigned char*)p;
            p = (unsigned short*)((char*)p + 1);
        }
        result = rx_validate_stream_arrival(connectionPtr, pkt);   // 0x00562800
        if (result != 0) goto LAB_55c;
    }
    pkt->header_size = (unsigned short)((char*)p - (char*)packetData);
    if (packetSize < pkt->header_size) {
        result = 2;
        format_sockaddr(addressString, (short*)&connectionPtr->tx_remote_addr);   // 0x0055db20
        ((void (__cdecl*)(int, char*, unsigned int, unsigned int))discard_log_append)((int)"%s received short packet %u < %u\n", addressString, packetSize, pkt->header_size);   // called through its non-variadic shape (the original's merged stack pop; C allowed the call without the prototype); cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x006267f0
        {
            rdp_stat* stats = g_rdp_stat;
            unsigned __int64* counter = &stats->discarded_too_short;
            (*counter)++;
        }
        connectionPtr->stat.discarded_too_short++;
        goto LAB_561;
    }
    pkt->data_size = packetSize - pkt->header_size;
    if (((short)pkt->options & 0x800) != 0) {
        result = rx_validate_fragment_arrival(connectionPtr, pkt);   // 0x00562680
    }
LAB_55c:
    if (result != 2) return result;
LAB_561:
    if (connectionPtr->tx_connected != 0) {
        tx_abort_connection(connectionPtr, 0x60000);   // 0x005603b0
        return result;
    } else {
        return result;
    }
}
