#include "rdplib.h"

// 0x1003b380 rx_append_ack (the Mac client's name) -- writes the ack that is due into ack_out and its bits into pflags: up to which number everything has
// come, or, when the first new one is more than 8 further, that number; then up to 15 bytes of mask. Returns how many bytes that is, 0 when no ack is
// due. Mistake of the DLL: that number is taken with a sign and the other isn't, so from 0x8000 on it is never found to be more than 8 further
unsigned int __cdecl rx_append_ack(connection_t* conn, unsigned short* ack_out, unsigned short* pflags)
{
    connection_t* c = conn;   // the DLL's bytes need this copy
    int result = 0;
    if (c->rx_msgid_count > 0) {
        short id = c->rx_msgid_lo;
        unsigned short receivedAllThru = c->rx_received_all_thru;
        int value = receivedAllThru;
        int diff = id;
        value &= 0xffff;
        diff -= value;
        if (diff > 8) {   // id has a sign and value doesn't: with a number of 0x8000 or more this never holds
            unsigned short net = htons(id);
            int hdr = (int)ack_out;
            *(unsigned short*)hdr = net;
            hdr += 2;
            ack_out = (unsigned short*)hdr;
            *pflags |= RDP_FLAG_MASKOFFSET;
            result = 2;
        } else {
            unsigned short net = htons(receivedAllThru);
            int hdr = (int)ack_out;
            *(unsigned short*)hdr = net;
            *pflags |= RDP_FLAG_ACKTHRU;
            id = c->rx_received_all_thru;
            hdr += 2;
            ack_out = (unsigned short*)hdr;
            short difference = id;
            result = 2;
            difference -= c->rx_msgid_hi;
            c->rx_msgid_lo = id;
            if (difference > 0) {
                c->rx_msgid_hi = id;
            }
        }
        short range = c->rx_msgid_hi;
        range -= c->rx_msgid_lo;
        int byteCount = range & 0xffff;
        byteCount = (byteCount + 7) >> 3;
        if ((unsigned short)byteCount >= 0xf) {
            byteCount = 0xf;
        }
        if ((unsigned short)byteCount > 0) {
            result = byteCount;
            int maskBytes = byteCount;
            *pflags |= result << 4;   // RDP_FLAG_ACK_MASK_LENGTH
            unsigned short* allThruField = &c->rx_received_all_thru;
            int offset = c->rx_msgid_lo - *allThruField;
            bitarray_copy(&c->rx_others_received, (unsigned char*)ack_out, offset, maskBytes & 0xffff);
            result = (maskBytes & 0xffff) + 2;
        }
        c->rx_msgid_count = 0;
    }
    return result;
}
