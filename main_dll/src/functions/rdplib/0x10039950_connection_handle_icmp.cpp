#include "rdplib.h"

// 0x10039950 connection_handle_icmp (the Mac client's name) -- an ICMP message about a packet of ours. For a traceroute's packet (is_trace) it is
// kept in trace_probes, at sequence_number; otherwise it is counted, and "port unreachable" drops the connection. sender_addr: the sockaddr_in it
// came from
void __cdecl connection_handle_icmp(connection_t* connection, unsigned char packet_type, unsigned char packet_subtype,
                                    unsigned char is_trace, unsigned char sequence_number, sockaddr_in* sender_addr)
{
    unsigned int now = time_get_ms();

    if (is_trace) {
        unsigned int index = sequence_number & 0xff;
        if (index >= connection->trace_next_index)
            return;
        if (connection->trace_probes == 0)
            return;

        trace_probe_t* probe = &connection->trace_probes[index];
        if (packet_type == 3 && packet_subtype == 3) {   // port unreachable: the packet has reached the other side
            unsigned int ttl = probe->ttl;
            if (connection->trace_max_ttl > ttl) {
                connection->trace_max_ttl = ttl;
                if (connection->trace_next_ttl > ttl) {
                    connection->trace_next_ttl = 1;
                    connection->trace_pass = connection->trace_pass + 1;
                }
            }
        }
        probe->reply_time = now - probe->time_sent;
        int from = sender_addr->sin_addr.s_addr;
        probe->icmp_type = packet_type;
        probe->icmp_from = from;
        probe->icmp_code = packet_subtype;
        connection->trace_time = now;
        connection->trace_en_route = 0;
        return;
    }

    switch (packet_type) {
    case 3:   // unreachable
        if (packet_subtype < 0x10) {
            unsigned int index = packet_subtype;
            g_rdp_stat->icmp_unreachable[index]++;   // 0x1005aacc
            connection->stat.icmp_unreachable[index]++;
        } else {
            g_rdp_stat->icmp_unknown++;   // 0x1005aacc
            connection->stat.icmp_unknown++;
        }
        break;
    case 4: {   // source quench
        g_rdp_stat->icmp_source_quench++;   // 0x1005aacc
        connection->stat.icmp_source_quench++;
        break;
    }
    case 0xb:   // the TTL has run out
        if (packet_subtype < 2) {
            unsigned int index = packet_subtype;
            g_rdp_stat->icmp_ttl_expired[index]++;   // 0x1005aacc
            connection->stat.icmp_ttl_expired[index]++;
        } else {
            g_rdp_stat->icmp_unknown++;   // 0x1005aacc
            connection->stat.icmp_unknown++;
        }
        break;
    case 0xc:   // parameter problem
        if (packet_subtype < 2) {
            unsigned int index = packet_subtype;
            g_rdp_stat->icmp_parameter_problem[index]++;   // 0x1005aacc
            connection->stat.icmp_parameter_problem[index]++;
        } else {
            g_rdp_stat->icmp_unknown++;   // 0x1005aacc
            connection->stat.icmp_unknown++;
        }
        break;
    default:
        return;
    }

    connection->rx_icmp_received++;
    connection->rx_icmp_type = packet_type;
    connection->rx_icmp_code = packet_subtype;
    connection->rx_icmp_time = time_get_ms();
    connection->rx_icmp_from = sender_addr->sin_addr.s_addr;
    if (packet_type == 3 && packet_subtype == 3)
        tx_abort_connection(connection, RDP_DISCONNECT_REASON_ICMP);
}
