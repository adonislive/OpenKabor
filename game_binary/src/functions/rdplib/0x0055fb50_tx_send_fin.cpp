// COMPILE_FLAGS: /Og /Oy
// Source shape: no volatile; tx_next_msgid's post-increment, and msg->msgid read back from tx_fin_msgid (conn+0x978).
// fast_malloc 0x005611b0 (rdplib.h)
// bitarray_setbit 0x00564640 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// msg_outgoing_init 0x005647a0 (rdplib.h)
// tx_enqueue_outgoing 0x0055f8f0 (rdplib.h)

// 0x0055fb50
unsigned int __cdecl tx_send_fin(connection_t* conn) {
    connection_t* c = conn;
    int result = 0;
    if (c->tx_fin_sent != 0) goto done;
    if (c->tx_connected == 0) goto done;
    if (c->tx_stopped != 0) goto done;
    {
        msg_outgoing_t* msg = (msg_outgoing_t*)fast_malloc(0x32);   // 0x005611b0
        if (!msg) { result = 2; goto done; }
        short seq_val = (short)c->tx_next_msgid;
        bitarray_t* bitarr = &c->tx_outstanding_packet_mask;
        seq_val -= (short)c->tx_acked_thru;
        int bit = seq_val;
        bit--;
        bit &= 0xffff;
        bitarray_setbit(bitarr, bit);   // 0x00564640
        int time = time_get_ms();// 0x00562fe0
        c->tx_time_last_guaranteed_send = time;
        short old = (short)c->tx_next_msgid++;
        c->tx_fin_msgid = old;
        msg->options = 0x4200;   // RDP_FLAG_FIN | RDP_FLAG_MSGID
        msg->msgid = c->tx_fin_msgid;
        msg_outgoing_init(msg);   // 0x005647a0
        tx_enqueue_outgoing(conn, msg);   // 0x0055f8f0
        c->tx_fin_sent = 1;
    }
done:
    return result;
}
