#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x0055f280 tx_validate_ack_arrival; PPC CodeWarrior's prototype:
//   tx_validate_ack_arrival(connection_t*, _rdp_header_t*, unsigned long*) -> uint32_t
//   getbit(unsigned char*, unsigned long)
// Mac (__Z23tx_validate_ack_arrivalP12connection_tP13_rdp_header_tPj) and rdp-main2 (tx.c:368) give rdp_header_t*, unsigned int* and uint32_t; those are used.
// The connection stays char* (theirs connection_t*): the body reuses its slot for one of the log's strings, and a connection_t* parameter with a char* copy builds 0 of 4.
// getbit takes unsigned char*/unsigned long.

// format_sockaddr 0x0055db20 (rdplib.h)
// discard_log_append 0x00563000 (rdplib.h)
extern "C" unsigned short __stdcall ntohs(unsigned short);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub)
// getbit 0x005646c0 (rdplib.h)

extern "C" char g_0x0062ffe0;

typedef void (__cdecl *FormatAddrFn)(char* buf, void* addr);
typedef void (__cdecl *LogMsgFn)(char* fmt, ...);

#pragma optimize("gty", on)

// 0x0055f280
unsigned int __cdecl tx_validate_ack_arrival(char* conn, rdp_header_t* packetHeader, unsigned int* headerDataSize) {
    unsigned long result = 0;
    unsigned short* dataPtr = packetHeader->ack;
    unsigned short flags = packetHeader->options;
    *headerDataSize = result;

    if ((flags & 4) && (flags & 8)) {
        char addr[64];
        result = 2;
        connection_t* c = (connection_t*)conn;   // conn itself is then reused for one of the log's strings
        ((FormatAddrFn)format_sockaddr)(addr, &c->tx_remote_addr);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        short f2 = (short)packetHeader->options;
        char* s1 = "MULTI ";   // 0x006268bc
        char* s3;
        char* s4;
        char* s5;
        char* s6;
        if ((f2 & 0x100) == 0) s1 = &g_0x0062ffe0;
        if (f2 & 0x001) { conn = "SYS "; s3 = "FRAG "; }   // 0x006268b4; 0x006268ac
        else            { conn = &g_0x0062ffe0; s3 = "FRAG "; }   // 0x006268ac
        if ((f2 & 0x800) == 0) s3 = &g_0x0062ffe0;
        s4 = (f2 & 0x200)  ? "MSGID " : &g_0x0062ffe0;   // 0x006268a4
        s5 = (f2 & 0x4000) ? "FIN " :&g_0x0062ffe0;   // 0x0062689c
        s6 = (f2 & 0x2000) ? "SYN " : &g_0x0062ffe0;   // 0x00626894

        discard_log_append("%s both ack bits set: %04x ( %s%s%s%s%s%s%s)\n",addr, (unsigned int)flags, s6, s5, s4, s3, conn, s1);   // 0x00626864

        g_rdp_stat->discarded_bad_ack_header++;
        c->stat.discarded_bad_ack_header++;
        goto done;
    }

    else if (((unsigned char)packetHeader->options & 0xc) != 0) {
        unsigned short raw = *dataPtr;
        dataPtr++;
        unsigned short ackSeq = ntohs(raw);   // 0x0056cf66
        short bits = (flags & 0xf0) >> 4;
        *headerDataSize = 2;

        if (bits != 0) {
            *headerDataSize = (unsigned long)(unsigned short)bits + 2;
            bits <<= 3;
            short curBit = bits - 8;
            short found = bits;
            unsigned long bitIndex = (unsigned short)curBit;
            int bitsS = bits;
            if ((int)bitIndex >= bitsS) goto lab_empty;
            do {
                if (getbit((unsigned char*)dataPtr, bitIndex)) {
                    found = curBit;
                }
                curBit++;
                bitIndex = (unsigned short)curBit;
            } while ((int)bitIndex < bitsS);

            if (found == bits) goto lab_empty;
            ackSeq = (unsigned short)(found + 1) + ackSeq;
            goto check_delta;

        lab_empty:
            {
                char addr[64];
                result = 2;
                ((FormatAddrFn)format_sockaddr)(addr, &((connection_t*)conn)->tx_remote_addr);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                ((LogMsgFn)discard_log_append)("%s last byte in ack mask is empty: %x\n",addr,   // cast kept on purpose (measured): without it the code differs; 0x0062683c
                    (unsigned int)*((unsigned char*)dataPtr + ((unsigned int)(unsigned short)bits >> 3) - 1));
                {
                    g_rdp_stat->discarded_bad_ackmask++;
                    ((connection_t*)conn)->stat.discarded_bad_ackmask++;
                }
            }
            goto done;
        }

    check_delta:
        {
            if ((short)((short)ackSeq - (short)((connection_t*)conn)->tx_next_msgid) < 0) {
                if ((short)((short)ackSeq - (short)((connection_t*)conn)->tx_next_msgid) >= -0x1000) goto done;
            }
            {
                char addr[64];
                ((FormatAddrFn)format_sockaddr)(addr, &((connection_t*)conn)->tx_remote_addr);   // cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                int signedDelta = (int)(short)(ackSeq - ((connection_t*)conn)->tx_next_msgid);
                unsigned int ackSeqU = (unsigned int)ackSeq;
                unsigned int expectedU = (unsigned int)((connection_t*)conn)->tx_next_msgid;
                ((LogMsgFn)discard_log_append)("%s ack for ancient/unsent: %i=%u-%u\n",addr, signedDelta, ackSeqU, expectedU);   // cast kept on purpose (measured): without it the code differs; 0x00626814

                short reDelta = (short)ackSeq - (short)((connection_t*)conn)->tx_next_msgid;
                result = 1;
                if (reDelta >= 0) {
                    g_rdp_stat->acks_for_unsent_messages++;
                    ((connection_t*)conn)->stat.acks_for_unsent_messages++;
                    goto done;
                }
                {
                    g_rdp_stat->discarded_old_ack++;
                    ((connection_t*)conn)->stat.discarded_old_ack++;
                }
            }
        }
        goto done;
    }

    else if ((flags & 0xf0) != 0) {
        result = 2;
        g_rdp_stat->discarded_mask_wo_ack++;
        ((connection_t*)conn)->stat.discarded_mask_wo_ack++;
    }

done:
    return result;
}
