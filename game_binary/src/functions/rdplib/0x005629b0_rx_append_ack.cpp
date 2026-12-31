// COMPILE_FLAGS: /Og /Oy
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" unsigned short __stdcall htons(unsigned short);   // 0x0056cf84 _htons@4 (library_names.h:145; WSOCK32 linker stub; the calls keep their HtonsFn cast)
// bitarray_copy 0x00564580 (rdplib.h)

// 0x005629b0
unsigned int __cdecl rx_append_ack(connection_t* conn, unsigned short* buf, unsigned short* pflags) {
    connection_t* c = conn;   // kept: without this local copy of the connection the code differs
    int result = 0;
    if (c->rx_msgid_count <= 0)
        goto earlyexit;
    {
        short id = (short)c->rx_msgid_lo;
        unsigned short receivedAllThru = c->rx_received_all_thru;
        int value = receivedAllThru;
        int diff = (int)id;
        value &= 0xffff;
        diff -= value;
        if (diff > 8) {
            unsigned short net = htons((unsigned short)id);   // 0x0056cf84
            int hdr = (int)buf;
            *(unsigned short*)hdr = net;
            hdr += 2;
            buf = (unsigned short*)hdr;
            *pflags |= 0x8;   // RDP_FLAG_MASKOFFSET
            result = 2;
        } else {
            unsigned short net = htons(receivedAllThru);   // 0x0056cf84
            int hdr = (int)buf;
            *(unsigned short*)hdr = net;
            *pflags |= 0x4;   // RDP_FLAG_ACKTHRU
            id = (short)c->rx_received_all_thru;
            hdr += 2;
            buf = (unsigned short*)hdr;
            short difference = id;
            result = 2;
            difference -= (short)c->rx_msgid_hi;
            c->rx_msgid_lo = id;
            if (difference > 0) {
                c->rx_msgid_hi = id;
            }
        }
        short range = (short)c->rx_msgid_hi;
        range -= (short)c->rx_msgid_lo;
        int byteCount = range & 0xffff;
        byteCount = (byteCount + 7) >> 3;
        if ((unsigned short)byteCount >= 0xf) {
            byteCount = 0xf;
        } else if ((unsigned short)byteCount <= 0) {
            goto done;
        }
        {
            result = byteCount;
            int cnt = byteCount;
            *pflags |= (unsigned short)(result << 4);
            unsigned short* w = &c->rx_received_all_thru;
            int offset = (int)c->rx_msgid_lo - (int)*w;
            bitarray_copy(&c->rx_others_received, (unsigned char*)buf, offset, cnt & 0xffff);   // 0x00564580
            result = (cnt & 0xffff) + 2;
        }
    done:
        c->rx_msgid_count = 0;
    }
earlyexit:
    return result;
}
