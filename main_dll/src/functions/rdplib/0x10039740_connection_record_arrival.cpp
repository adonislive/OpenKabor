#include "rdplib.h"

// 0x10039740 connection_record_arrival (the Mac client's name) -- takes over what a good packet says: that the other side has dropped or closed the
// connection, its numbers, its ack. is_duplicate gets 1 when the message has come before; it is acknowledged again all the same
void __cdecl connection_record_arrival(connection_t* c, rdp_header_t* header, unsigned int* is_duplicate)
{
    *is_duplicate = 0;
    rx_record_packet_arrival(c);
    unsigned short options = header->options;
    unsigned short aborted = options & RDP_FLAG_RESET;   // the other side has dropped the connection
    if (0 != aborted && c->tx_connected != 0) {   // 0 in front: the other way round the compiler tests the high byte alone
        tx_abort_connection(c, RDP_DISCONNECT_REASON_PEER_RESET);
        return;
    }
    if (((short)header->options & RDP_FLAG_STOP) != 0 && c->tx_stopped == 0)
        tx_received_stopped(c);
    rx_record_seqnum_arrival(c, header);
    tx_record_ack_arrival(c, header);
    if (((short)header->options & RDP_FLAG_MSGID) != 0) {
        unsigned int duplicate = rx_record_msgid_arrival(c, header->msgid);
        *is_duplicate = duplicate;
        if (duplicate != 0) {
            g_rdp_stat->duplicate_packets_rx++;   // 0x1005aacc
            g_rdp_stat->duplicate_bytes_rx += header->data_size;   // 0x1005aacc
            c->stat.duplicate_packets_rx++;
            c->stat.duplicate_bytes_rx += header->data_size;
        } else {
            g_rdp_stat->guaranteed_packets_rx++;   // 0x1005aacc
            g_rdp_stat->guaranteed_bytes_rx += header->data_size;   // 0x1005aacc
            c->stat.guaranteed_packets_rx++;
            c->stat.guaranteed_bytes_rx += header->data_size;
        }
    } else {
        if (header->data_size > 0) {
            g_rdp_stat->best_effort_packets_rx++;   // 0x1005aacc
            g_rdp_stat->best_effort_bytes_rx += header->data_size;   // 0x1005aacc
            c->stat.best_effort_packets_rx++;
            c->stat.best_effort_bytes_rx += header->data_size;
        }
    }
    g_rdp_stat->header_bytes_rx += header->header_size;   // 0x1005aacc
    c->stat.header_bytes_rx += header->header_size;
    if (((short)header->options & RDP_FLAG_MSGID) != 0)
        tx_set_delayed_ack(c);
}
