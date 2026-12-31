#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x00562580 rx_validate_msgid_arrival
// Reg alloc: ESI=c, EDI=h, EBX=1(result)
// SUB ESP,0x40 for buf[64]

// format_sockaddr 0x0055db20 (rdplib.h)
// discard_log_append 0x00563000 (rdplib.h)
extern "C" char g_0x0062ffe0;

typedef void (__cdecl *FormatAddrFn)(char* buf, void* addr);

#pragma optimize("gty", on)
// 0x00562580
unsigned int __cdecl rx_validate_msgid_arrival(connection_t* c, rdp_header_t* h) {
    char buf[64];
    int result = 0;

    if ((short)c->rx_syn_recvd == 0) goto done;

    {
        short msgId = (short)h->msgid;
        short diff = msgId - (short)c->rx_received_all_thru;

        if ((short)(diff - 0x78) >= 0) goto log_error;

        if (((short)h->options & 0x2000) == 0) goto done;
        if (msgId == (short)c->rx_syn_msgid) goto done;
    }

log_error:
    {
        result = 1;
        ((FormatAddrFn)format_sockaddr)(buf, &c->tx_remote_addr);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)

        char* typeStr;
        if ((short)h->options & 0x2000) {
            typeStr = "SYN ";   // 0x00626894
        } else {
            typeStr = &g_0x0062ffe0;
        }

        unsigned int msgId = (unsigned short)(short)h->msgid;
        unsigned int lastId = (unsigned short)(short)c->rx_received_all_thru;
        int connLastMsg = (unsigned short)(short)c->rx_syn_msgid;
        int diff_signed = (int)(short)((short)h->msgid - (short)c->rx_received_all_thru);

        discard_log_append("%s bad msgid %i=%u-%u-%u, %s%u\n", buf, diff_signed, msgId, lastId, 0x78, typeStr, connLastMsg);   // 0x006268e0

        g_rdp_stat->discarded_old_msgid++;
        c->stat.discarded_old_msgid++;
    }

done:
    return result;
}
#pragma optimize("s", on)
