#include "rdplib.h"
extern "C" char emptyText[];   // 0x1005e130: the empty text; UI.h has it too, but rdplib doesn't include that

typedef void (__cdecl *LogMsgFn)(char* fmt, ...);   // discard_log_append without the header's throw(): two of its calls need that for the DLL's bytes

// 0x10037550 tx_validate_ack_arrival (the Mac client's name) -- checks the ack in a packet's header. Returns 0 when it is good or there is none, 1
// for a message not sent yet or more than 0x1000 back, 2 for a bad one; headerDataSize gets the bytes that the ack and its mask take.
// Mistake of the DLL: the log text for both ack bits has places for seven option names and gets six; in the seventh it writes the packet's own
// bytes, from the ack on up to the first 0
unsigned int __cdecl tx_validate_ack_arrival(connection_t* conn, rdp_header_t* packetHeader, unsigned int* headerDataSize)
{
    unsigned long result = 0;
    unsigned short* dataPtr = packetHeader->ack;
    unsigned short flags = packetHeader->options;
    *headerDataSize = 0;

    if ((flags & RDP_FLAG_ACKTHRU) && (flags & RDP_FLAG_MASKOFFSET)) {
        char addr[64];
        result = 2;
        format_sockaddr(addr, &conn->tx_remote_addr);
        short options = packetHeader->options;   // the bytes need it beside flags
        discard_log_append("%s both ack bits set: %04x ( %s%s%s%s%s%s%s)\n", addr, flags,
                           (options & RDP_FLAG_SYN) ? "SYN " : emptyText,        // 0x1005e130
                           (options & RDP_FLAG_FIN) ? "FIN " : emptyText,        // 0x1005e130
                           (options & RDP_FLAG_MSGID) ? "MSGID " : emptyText,    // 0x1005e130
                           (options & RDP_FLAG_FRAGMENT) ? "FRAG " : emptyText,  // 0x1005e130
                           (options & RDP_FLAG_SYSTEM) ? "SYS " : emptyText,     // 0x1005e130
                           (options & RDP_FLAG_MULTI) ? "MULTI " : emptyText);   // 0x1005e130
        g_rdp_stat->discarded_bad_ack_header++;   // 0x1005aacc
        conn->stat.discarded_bad_ack_header++;
    }

    else if ((packetHeader->options & (RDP_FLAG_ACKTHRU | RDP_FLAG_MASKOFFSET)) != 0) {
        unsigned short ackSeq = ntohs(*dataPtr++);
        short bits = (flags & RDP_FLAG_ACK_MASK_LENGTH) >> 4;   // the mask's bytes, below its bits: the DLL's bytes need one variable for both
        *headerDataSize = 2;

        if (bits != 0) {
            *headerDataSize = (unsigned short)bits + 2;
            bits <<= 3;
            short found = bits;
            for (short curBit = bits - 8; (unsigned short)curBit < bits; curBit++) {   // the mask's last byte
                if (getbit((unsigned char*)dataPtr, (unsigned short)curBit)) found = curBit;
            }
            if (found == bits) {
                char addr[64];
                result = 2;
                format_sockaddr(addr, &conn->tx_remote_addr);
                ((LogMsgFn)discard_log_append)("%s last byte in ack mask is empty: %x\n", addr, ((unsigned char*)dataPtr)[((unsigned short)bits >> 3) - 1]);
                g_rdp_stat->discarded_bad_ackmask++;   // 0x1005aacc
                conn->stat.discarded_bad_ackmask++;
                goto done;
            }
            ackSeq = found + 1 + ackSeq;
        }

        if ((short)(ackSeq - conn->tx_next_msgid) >= 0 || (short)(ackSeq - conn->tx_next_msgid) < -0x1000) {
            char addr[64];
            format_sockaddr(addr, &conn->tx_remote_addr);
            ((LogMsgFn)discard_log_append)("%s ack for ancient/unsent: %i=%u-%u\n", addr, (short)(ackSeq - conn->tx_next_msgid), ackSeq, conn->tx_next_msgid);
            result = 1;
            if ((short)(ackSeq - conn->tx_next_msgid) >= 0) {
                g_rdp_stat->acks_for_unsent_messages++;   // 0x1005aacc
                conn->stat.acks_for_unsent_messages++;
            } else {
                g_rdp_stat->discarded_old_ack++;   // 0x1005aacc
                conn->stat.discarded_old_ack++;
            }
        }
    }

    else if ((flags & RDP_FLAG_ACK_MASK_LENGTH) != 0) {
        result = 2;
        g_rdp_stat->discarded_mask_wo_ack++;   // 0x1005aacc
        conn->stat.discarded_mask_wo_ack++;
    }

done:
    return result;
}
