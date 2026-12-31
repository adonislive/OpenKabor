#include "rdplib.h"

// 0x10037ef0 tx_send_alive (the Mac client's name) -- sends an empty message that has to be acknowledged, to see whether the other side is still
// there; none after the FIN. Returns 0, or 2 without memory
unsigned int __cdecl tx_send_alive(connection_t* conn)
{
    int result = 0;
    if (conn->tx_fin_sent == 0 && conn->tx_connected != 0 && conn->tx_stopped == 0) {
        msg_outgoing_t* msg = (msg_outgoing_t*)fast_malloc(sizeof(msg_outgoing_t) + 2);
        if (msg == 0) {
            result = 2;
        } else {
            msg->options = RDP_FLAG_MSGID | RDP_FLAG_SYSTEM;
            bitarray_setbit(&conn->tx_outstanding_packet_mask, (unsigned short)(conn->tx_next_msgid - conn->tx_acked_thru - 1));
            conn->tx_time_last_guaranteed_send = time_get_ms();
            short msgid = conn->tx_next_msgid++;   // the bytes need this copy
            msg->msgid = msgid;
            msg_outgoing_init(msg);
            tx_enqueue_outgoing(conn, msg);
        }
    }
    return result;
}
