#include "rdplib.h"

// 0x10037e20 tx_send_fin (the Mac client's name) -- sends the last message (FIN), once, unless the connection was dropped or the other side has
// closed. Returns 0, or 2 without memory
unsigned int __cdecl tx_send_fin(connection_t* conn)
{
    int result = 0;
    if (conn->tx_fin_sent == 0 && conn->tx_connected != 0 && conn->tx_stopped == 0) {
        msg_outgoing_t* msg = (msg_outgoing_t*)fast_malloc(sizeof(msg_outgoing_t) + 2);
        if (msg == 0) {
            result = 2;
        } else {
            bitarray_setbit(&conn->tx_outstanding_packet_mask, (unsigned short)(conn->tx_next_msgid - conn->tx_acked_thru - 1));
            conn->tx_time_last_guaranteed_send = time_get_ms();
            short msgid = conn->tx_next_msgid++;   // the bytes need this copy
            conn->tx_fin_msgid = msgid;
            msg->options = RDP_FLAG_FIN | RDP_FLAG_MSGID;
            msg->msgid = conn->tx_fin_msgid;
            msg_outgoing_init(msg);
            tx_enqueue_outgoing(conn, msg);
            conn->tx_fin_sent = 1;
        }
    }
    return result;
}
