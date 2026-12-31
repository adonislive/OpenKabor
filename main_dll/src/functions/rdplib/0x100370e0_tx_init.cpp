#include <stdlib.h>
#include "rdplib.h"

inline void txq_init(txq_t* queue)
{
    list_init(&queue->list, 0, 0, 0);
    queue->queue_size = 0;
}

// 0x100370e0 tx_init (the Mac client's name) -- sets up the sending side of a new connection to address: empty queues, a random first message number,
// 500 ms as the round trip. Until its first message is acknowledged the connection may wait 10 seconds for that and 5 for any packet
void __cdecl tx_init(connection_t* c, rdp_t* rdp, sockaddr* address)
{
    srand(time_get_ms());

    c->tx_remote_addr = *address;

    memset(&c->trace_remote_addr, 0, sizeof(c->trace_remote_addr));

    unsigned short addressFamily = address->sa_family;
    switch (addressFamily) {
    case AF_INET:
        c->tx_socket = rdp->udp_socket;
        c->trace_remote_addr = *address;
        {
            unsigned short* trace_port = &((sockaddr_in*)&c->trace_remote_addr)->sin_port;
            unsigned short port = ntohs(*trace_port);
            *trace_port = htons((unsigned short)(port | 0x8000));
        }
        break;
    case AF_IPX:
        c->tx_socket = rdp->ipx_socket;
        break;
    case AF_COMPORT:   // a serial line
        c->tx_socket = -1;
        break;
    }

    c->trace_socket = rdp->trace_socket;

    int random_number = rand();
    c->tx_next_msgid = (unsigned short)random_number;
    c->tx_acked_thru = (unsigned short)(random_number - 1);
    c->tx_next_seqnum = 0;
    c->tx_next_fragid = 0;

    c->tx_time_last_guaranteed_send = time_get_ms();
    bitarray_clear(&c->tx_outstanding_packet_mask);
    txq_init(&c->tx_outstanding_packets);
    txq_init(&c->tx_virgin_packets);
    txq_init(&c->tx_delayed_packets);
    bandwidth_init(&c->tx_bandwidth);

    c->tx_send_buffer_size = 0x1f40;   // 8000
    memset(c->tx_guaranteed_stream_seqnum, 0, sizeof(c->tx_guaranteed_stream_seqnum));

    c->tx_time_since_bandwidth_change = time_get_ms();
    c->tx_modem = 0;

    timeout_init(&c->tx_rt_tracker, 0x1f4, 1);   // 500 ms

    c->tx_syn_sent = 0;
    c->tx_syn_acked = 0;
    c->tx_syn_msgid = c->tx_next_msgid;
    c->tx_fin_sent = 0;
    c->tx_fin_acked = 0;
    c->tx_fin_msgid = 0;
    c->tx_connected = 1;
    c->tx_stopped = 0;
    c->tx_disconnect_reason = 0;
    c->tx_enqueued_disconnect_msg = 0;
    c->tx_max_message_age = 10000;
    c->tx_max_service_outage = 5000;
    c->tx_delayed_ack = 0;
    c->tx_ack_time = 0;
    c->tx_last_rt_time = 0;
    c->tx_all_acked_event = 0;
    c->tx_all_acked = 0;
    c->trace_udp_ttl = rdp->udp_socket_ttl;
}