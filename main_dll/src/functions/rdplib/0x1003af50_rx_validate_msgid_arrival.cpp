#include "rdplib.h"
extern "C" char emptyText[];   // 0x1005e130: the empty text; UI.h has it too, but rdplib doesn't include that

// 0x1003af50 rx_validate_msgid_arrival (the Mac client's name) -- checks a reliable message's number. Returns 0 when it is good, also when it has come
// before (rx_record_msgid_arrival finds that), 1 when it is RDP_WINDOW or more ahead of rx_received_all_thru, or a SYN with another number than the first
// message. Until that one has come nothing is checked
unsigned int __cdecl rx_validate_msgid_arrival(connection_t* c, rdp_header_t* header)
{
    char address[64];
    int result = 0;

    if (c->rx_syn_recvd != 0) {
        short number = header->msgid;
        short diff = number - c->rx_received_all_thru;

        if ((short)(diff - RDP_WINDOW) >= 0 ||
            (((short)header->options & RDP_FLAG_SYN) != 0 && number != (short)c->rx_syn_msgid)) {
            result = 1;
            format_sockaddr(address, &c->tx_remote_addr);

            char* synText;
            if ((short)header->options & RDP_FLAG_SYN) {
                synText = "SYN ";
            } else {
                synText = emptyText;   // 0x1005e130
            }

            unsigned int msgId = header->msgid;
            unsigned int allThru = c->rx_received_all_thru;
            int synId = c->rx_syn_msgid;
            int diff_signed = (short)(header->msgid - c->rx_received_all_thru);

            discard_log_append("%s bad msgid %i=%u-%u-%u, %s%u\n", address, diff_signed, msgId, allThru, RDP_WINDOW, synText, synId);

            g_rdp_stat->discarded_old_msgid++;   // 0x1005aacc
            c->stat.discarded_old_msgid++;
        }
    }
    return result;
}
