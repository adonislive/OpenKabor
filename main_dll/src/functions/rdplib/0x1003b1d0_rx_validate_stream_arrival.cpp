#include "rdplib.h"
typedef void (__cdecl *LogMsgFn)(char* fmt, ...);   // discard_log_append without the header's throw(), which the DLL's bytes need here

// 0x1003b1d0 rx_validate_stream_arrival (the Mac client's name) -- checks a packet's stream. Returns 0, or 2 when it is 20 or more
unsigned int __cdecl rx_validate_stream_arrival(connection_t* c, rdp_header_t* header)
{
    char address[64];
    int result = 0;
    if (header->stream >= RDP_MAX_STREAMS) {
        result = 2;
        format_sockaddr(address, &c->tx_remote_addr);
        unsigned int streamId = header->stream;
        ((LogMsgFn)discard_log_append)("%s bad stream id: %u >= %u\n", address, streamId, RDP_MAX_STREAMS);
        g_rdp_stat->discarded_bad_stream++;   // 0x1005aacc
        c->stat.discarded_bad_stream++;
    }
    return result;
}
