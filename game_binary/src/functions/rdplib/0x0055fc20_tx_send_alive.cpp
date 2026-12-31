// 0x0055fc20 tx_send_alive
// Source shape: tx_send_fin's (0x0055fb50) form without its conn+0x978 store and re-read; the local s gives
// LEA EDX,[EAX+1] and the store of AX to msg+0x1A.

// fast_malloc 0x005611b0 (rdplib.h)
// bitarray_setbit 0x00564640 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// msg_outgoing_init 0x005647a0 (rdplib.h)
// tx_enqueue_outgoing 0x0055f8f0 (rdplib.h)


#pragma optimize("gt", on)
// 0x0055fc20
unsigned int __cdecl tx_send_alive(connection_t* conn) {
    connection_t* c = conn;
    int result = 0;
    if (c->tx_fin_sent != 0) goto done;
    if (c->tx_connected == 0) goto done;
    if (c->tx_stopped != 0) goto done;
    {
        msg_outgoing_t* msg = (msg_outgoing_t*)fast_malloc(0x32);   // 0x005611b0
        if (!msg) { result = 2; goto done; }
        msg->options = 0x0201;   // RDP_FLAG_MSGID | RDP_FLAG_SYSTEM
        short seq = (short)c->tx_next_msgid;
        bitarray_t* bitarr = &c->tx_outstanding_packet_mask;
        seq -= (short)c->tx_acked_thru;
        int bit = seq;
        bit--;
        bit &= 0xffff;
        bitarray_setbit(bitarr, bit);   // 0x00564640
        int time = time_get_ms();   // 0x00562fe0
        c->tx_time_last_guaranteed_send = time;
        short s = (short)c->tx_next_msgid;
        c->tx_next_msgid = (short)(s + 1);
        msg->msgid = s;
        msg_outgoing_init(msg);   // 0x005647a0
        tx_enqueue_outgoing(conn, msg);   // 0x0055f8f0
    }
done:
    return result;
}
#pragma optimize("s", on)
