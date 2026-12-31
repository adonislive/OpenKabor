#include "rdplib.h"
typedef void (__cdecl *LogMsgFn)(char* fmt, ...);   // discard_log_append without the header's throw(), which the DLL's bytes need here

// 0x1003b050 rx_validate_fragment_arrival (the Mac client's name) -- checks a part of a larger message. Returns 0 when it is good, 2 when its number or
// total is wrong, when it isn't the last and doesn't have 0x200 bytes, or when it doesn't fit the parts that are there. Mistakes of the DLL: the last
// one's size isn't checked; with more than 0x200 bytes it is written past the message's end; and the log text for a wrong number has five places and
// gets four numbers, so the fifth has no meaning
unsigned int __cdecl rx_validate_fragment_arrival(connection_t* c, rdp_header_t* header)
{
    char address[64];
    int result = 0;

    unsigned short fragIdx = header->frag_number;
    unsigned short fragCnt = header->frag_total;

    if (fragIdx < fragCnt
        && fragCnt >= 2
        && (fragIdx + 1 == fragCnt
            || header->data_size == RDP_PART_SIZE))
    {
        msg_arrival_t* arrival = (msg_arrival_t*)list_find_link_by_key(&c->rx_reassembly_pool, &header->fragid);
        if (arrival != 0) {
            result = msg_arrival_validate_fragment_arrival(arrival, header);
            if (result != 0) {
                format_sockaddr(address, &c->tx_remote_addr);
                ((LogMsgFn)discard_log_append)(
                    "%s bad fragment size fragid:%u part:%u/%u msgid:%u a_total:%u a_msgid:%u\n",
                    address,
                    header->fragid,
                    header->frag_number,
                    header->frag_total,
                    header->msgid,
                    arrival->frag_total,
                    arrival->msgid
                );
                g_rdp_stat->discarded_bad_fragment_size++;   // 0x1005aacc
                c->stat.discarded_bad_fragment_size++;
            }
        }
    }
    else
    {
        result = 2;
        format_sockaddr(address, &c->tx_remote_addr);
        ((LogMsgFn)discard_log_append)(
            "%s bad fragment: %u %u %u %u %u\n",
            address,
            header->frag_number,
            header->frag_total,
            RDP_PART_SIZE,
            header->data_size
        );
        g_rdp_stat->discarded_bad_fragment++;   // 0x1005aacc
        c->stat.discarded_bad_fragment++;
    }

    return result;
}
