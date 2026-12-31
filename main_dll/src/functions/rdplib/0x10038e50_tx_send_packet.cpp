#include "rdplib.h"

// 0x10038e50 tx_send_packet (the Mac client's name) -- sends one packet: options, packet number and the acks that are due, then data (0: none).
// Returns 0 or the error of usend or serial_send: 1 drops the connection, 5 counts as a tenth of a second of sending
unsigned int __cdecl tx_send_packet(connection_t* conn, char* data, unsigned int size, unsigned short options)
{
    iov_t vecs[2];
    unsigned char msgBuf[24];

    *(unsigned short*)msgBuf = options;

    if (conn->tx_connected == 0) {
        *(unsigned short*)msgBuf |= RDP_FLAG_RESET;
    } else if (conn->cn_closed != 0) {
        *(unsigned short*)msgBuf |= RDP_FLAG_STOP;
    }

    *(unsigned short*)(msgBuf + 2) = htons(conn->tx_next_seqnum);

    int ackSize = rx_append_ack(conn, (unsigned short*)(msgBuf + 4), (unsigned short*)msgBuf);

    int headerSize = ackSize + 4;
    conn->tx_delayed_ack = 0;

    if (ackSize != 0) {
        if (data != 0) {
            g_rdp_stat->ack_and_data_packets_tx++;   // 0x1005aacc
            conn->stat.ack_and_data_packets_tx++;
        } else {
            g_rdp_stat->ack_only_packets_tx++;   // 0x1005aacc
            conn->stat.ack_only_packets_tx++;
        }
    }

    vecs[0].data = msgBuf;
    vecs[0].size = headerSize;
    vecs[1].data = data;
    vecs[1].size = size;
    short hdrVal = htons((unsigned short)*(int*)msgBuf);
    *(unsigned short*)msgBuf = hdrVal;

    int sendResult;
    if (((sockaddr_com*)&conn->tx_remote_addr)->scom_family == AF_COMPORT) {   // a serial line
        sendResult = serial_send(&conn->cn_rdp->serial, vecs, 2, (sockaddr_com*)&conn->tx_remote_addr);
    } else {
        sendResult = usend(conn->tx_socket, vecs, 2, &conn->tx_remote_addr,
                                  conn->cn_rdp->encrypt,
                                  conn->cn_rdp->crc);
        time_get_ms();
    }

    g_rdp_stat->sendto_calls++;   // 0x1005aacc

    if (sendResult != 0) {
        if (g_rdp_stat->last_sendto_failed != 0) {   // 0x1005aacc
            g_rdp_stat->sendto_consecutive_failures++;   // 0x1005aacc
        }
        g_rdp_stat->last_sendto_failed = 1;   // 0x1005aacc
        g_rdp_stat->sendto_failures++;   // 0x1005aacc
    } else {
        g_rdp_stat->last_sendto_failed = 0;   // 0x1005aacc
    }

    switch (sendResult) {
    case 0:
        bandwidth_enqueue_bytes(&conn->tx_bandwidth, headerSize + size + IP_UDP_HEADER_SIZE);
        conn->tx_next_seqnum++;
        break;
    case 1:
        tx_abort_connection(conn, RDP_DISCONNECT_REASON_SEND_ERROR);
        break;
    case 5:
        bandwidth_enqueue_bytes(&conn->tx_bandwidth, conn->tx_bandwidth.bandwidth / 10);
        break;
    }

    return sendResult;
}
