// COMPILE_FLAGS: /Og /Oy
// 0x00560b70 tx_send_packet
// Source shape: the post-send test reads last_sendto_failed (+0x350) as one 64-bit value, which gives the original's
//   mov edx,[eax+0x350]; mov ecx,[eax+0x354]; or edx,ecx; je   (+0x160)
// where a || of its two halves gives two compares and an extra block.

#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" unsigned short __stdcall htons(unsigned short val);   // 0x0056cf84 _htons@4 (library_names.h:145; WSOCK32 linker stub)
// rx_append_ack 0x005629b0 (rdplib.h)
// serial_send 0x00563730 (rdplib.h)
// usend 0x00564060 (rdplib.h)
// bandwidth_enqueue_bytes 0x00564440 (rdplib.h)
// tx_abort_connection 0x005603b0 (rdplib.h)

// 0x00560b70
unsigned int __cdecl tx_send_packet(connection_t* conn, char* packetData, unsigned int packetSize, unsigned short packetFlags)
{
    iov_t vecs[2];
    unsigned char msgBuf[24];   // label: the wire header being built -- options (2 bytes), seqnum (2), then rx_append_ack's fields; rdp_header_t is the parsed form, not these bytes

    int zero = 0;
    connection_t* c = conn;
    *(unsigned short*)msgBuf = packetFlags;

    if (c->tx_connected == zero) {
        *(unsigned short*)msgBuf |= 0x8000;
    } else if (c->cn_closed != zero) {
        *(unsigned short*)msgBuf |= 0x400;
    }

    *(unsigned short*)(msgBuf + 2) = htons(c->tx_next_seqnum);   // 0x0056cf84

    int headerSize = rx_append_ack(conn, (unsigned short*)((char*)(msgBuf + 4)), (unsigned short*)(msgBuf));   // 0x005629b0

    char** ppd = &packetData;
    void* pd = *ppd;
    int totalPacketSize = headerSize + 4;
    c->tx_delayed_ack = zero;

    if (headerSize != zero) {
        unsigned __int64* stats = (unsigned __int64*)g_rdp_stat;   // label: one pointer walks from g_rdp_stat to the counter, as the original's does
        if (pd != 0) {
            stats = &((rdp_stat*)stats)->ack_and_data_packets_tx;
            (*stats)++;
            c->stat.ack_and_data_packets_tx++;
        } else {
            stats = &((rdp_stat*)stats)->ack_only_packets_tx;
            (*stats)++;
            c->stat.ack_only_packets_tx++;
        }
    }

    unsigned int* pps = &packetSize;
    int ps = *pps;
    vecs[0].data = msgBuf;
    vecs[0].size = totalPacketSize;
    vecs[1].data = pd;
    vecs[1].size = ps;
    short hdrVal = htons((unsigned short)*(int*)msgBuf);   // 0x0056cf84
    *(unsigned short*)msgBuf = hdrVal;

    int sendResult;
    if (((sockaddr_com*)&c->tx_remote_addr)->scom_family == 0x45) {   // a serial address
        sendResult = serial_send(&c->cn_rdp->serial, vecs, 2, (sockaddr_com*)&c->tx_remote_addr);   // 0x00563730
    } else {
        sendResult = usend(c->tx_socket, vecs, 2, (const void*)&c->tx_remote_addr,   // 0x00564060
                                  c->cn_rdp->encrypt,
                                  c->cn_rdp->crc);
        ((int)time_get_ms() /* 0x00562fe0 */);
    }

    rdp_stat* stats = g_rdp_stat;
    unsigned __int64* totalSent = &stats->sendto_calls;
    (*totalSent)++;

    if (sendResult != zero) {
        stats = g_rdp_stat;
        if (stats->last_sendto_failed != 0) {
            stats = (rdp_stat*)&stats->sendto_consecutive_failures;   // label: the same pointer walks to the counter, as above
            (*(unsigned __int64*)stats)++;
            stats = g_rdp_stat;
        }
        ((unsigned int*)&stats->last_sendto_failed)[0] = 1;   // label: last_sendto_failed's two halves are stored apart, g_rdp_stat reloaded between (as the original does)
        stats = g_rdp_stat;
        ((unsigned int*)&stats->last_sendto_failed)[1] = zero;
        stats = g_rdp_stat;
        unsigned __int64* failed = &stats->sendto_failures;
        (*failed)++;
    } else {
        rdp_stat* s = g_rdp_stat;
        ((unsigned int*)&s->last_sendto_failed)[0] = zero;   // label: the same two halves
        stats = g_rdp_stat;
        ((unsigned int*)&stats->last_sendto_failed)[1] = zero;
    }

    switch (sendResult) {
    case 0:
        bandwidth_enqueue_bytes(&c->tx_bandwidth, (unsigned int)(int)(totalPacketSize + ps + 0x1c));   // 0x00564440
        c->tx_next_seqnum++;
        break;
    case 1:
        tx_abort_connection(conn, 0x70000);   // 0x005603b0
        break;
    case 5:
        bandwidth_enqueue_bytes(&c->tx_bandwidth, (unsigned int)(int)(c->tx_bandwidth.bandwidth / 10));   // 0x00564440
        break;
    }

    return sendResult;
}
