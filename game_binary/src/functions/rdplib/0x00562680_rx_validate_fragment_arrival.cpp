#include "rdplib.h"   // rdplib declarations (real names, one header)

// 0x00562680 rx_validate_fragment_arrival
// Source shape: the if/else layout with result = 2 in the fail path (the prologue's form)

// list_find_link_by_key 0x00561f40 (rdplib.h)
// msg_arrival_validate_fragment_arrival 0x00561530 (rdplib.h)
// format_sockaddr 0x0055db20 (rdplib.h)
// discard_log_append 0x00563000 (rdplib.h)

typedef void (__cdecl *FormatAddrFn)(char* buf, void* addr);
typedef void (__cdecl *LogMsgFn)(char* fmt, ...);

#pragma optimize("gty", on)

// 0x00562680
unsigned int __cdecl rx_validate_fragment_arrival(connection_t* c, rdp_header_t* h) {
    char buf[64];
    int result = 0;

    unsigned short fragIdx = h->frag_number;
    unsigned short fragCnt = h->frag_total;

    if (fragIdx < fragCnt
        && fragCnt >= 2
        && ((unsigned int)fragIdx + 1 == (unsigned int)fragCnt
            || (short)h->data_size == 0x200))
    {
        // success path - THEN (fall-through)
        int node = (int)list_find_link_by_key((list_t*)&c->rx_reassembly_pool, &h->fragid);   // 0x00561f40
        if (node != 0) {
            msg_arrival_t* nodeBuf = (msg_arrival_t*)((rdp_link_t*)node)->item;
            if (nodeBuf != 0) {
                result = msg_arrival_validate_fragment_arrival(nodeBuf, h);   // 0x00561530
                if (result != 0) {
                    ((FormatAddrFn)format_sockaddr)(buf, &c->tx_remote_addr);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    ((LogMsgFn)discard_log_append)(   // cast kept on purpose (measured): without it the code differs
                        "%s bad fragment size fragid:%u part:%u/%u msgid:%u a_total:%u a_msgid:%u\n",   // 0x00626924
                        buf,
                        (unsigned int)h->fragid,
                        (unsigned int)h->frag_number,
                        (unsigned int)h->frag_total,
                        (unsigned int)h->msgid,
                        (unsigned int)nodeBuf->frag_total,
                        (unsigned int)nodeBuf->msgid
                    );
                    g_rdp_stat->discarded_bad_fragment_size++;
                    c->stat.discarded_bad_fragment_size++;
                }
            }
        }
    }
    else
    {
        // fail path - ELSE (jump target)
        result = 2;
        ((FormatAddrFn)format_sockaddr)(buf, &c->tx_remote_addr);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        ((LogMsgFn)discard_log_append)(   // cast kept on purpose (measured): without it the code differs
            "%s bad fragment: %u %u %u %u %u\n",   // 0x00626900
            buf,
            (unsigned int)h->frag_number,
            (unsigned int)h->frag_total,
            0x200,
            (unsigned int)h->data_size
        );
        g_rdp_stat->discarded_bad_fragment++;
                    c->stat.discarded_bad_fragment++;
    }

    return result;
}
