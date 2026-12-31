#include "rdplib.h"   // rdplib declarations (real names, one header)

// 0x00562800 rx_validate_stream_arrival
// format_sockaddr 0x0055db20 (rdplib.h)
// discard_log_append 0x00563000 (rdplib.h)
typedef void (__cdecl *FormatAddrFn)(char* buf, void* addr);
typedef void (__cdecl *LogMsgFn)(char* fmt, ...);
#pragma optimize("gty", on)
// 0x00562800
unsigned int __cdecl rx_validate_stream_arrival(connection_t* c, rdp_header_t* h) {
    char buf[64];
    int result = 0;
    if (h->stream >= 0x14) {
        result = 2;
        ((FormatAddrFn)format_sockaddr)(buf, &c->tx_remote_addr);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        unsigned int streamId = h->stream;
        ((LogMsgFn)discard_log_append)("%s bad stream id: %u >= %u\n", buf, streamId, 0x14);   // cast kept on purpose (measured): without it the code differs; 0x00626970
        g_rdp_stat->discarded_bad_stream++;
        c->stat.discarded_bad_stream++;
    }
    return result;
}
#pragma optimize("s", on)
