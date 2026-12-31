// 0x0055e7e0 connection_handle_icmp. Source shape: case-3 inline-else counter (cross-jumped, burns a tick that fixes case-4 ECX),
// b/c goto/fallthrough, default:return (types 5-0xa return), load-first tail.

#include "rdplib.h"   // rdplib declarations (real names, one header)

// tx_abort_connection 0x005603b0 (rdplib.h)

#pragma optimize("t", on)
// 0x0055e7e0
void __cdecl connection_handle_icmp(connection_t* connection, unsigned char packet_type, unsigned char packet_subtype,
                          unsigned char is_encrypted, unsigned char sequence_number, int* sender_addr)   // Mac's types (connection_t*, uchar x4, sockaddr_in*), but the address stays int*: a sockaddr_in in rdplib.h builds 0 of 4
{
    connection_t** cp = &connection;
    unsigned int current_time_ms = time_get_ms() /* 0x00562fe0 */;

    if (is_encrypted) {
        connection_t* c = *cp;
        unsigned int sm = sequence_number & 0xff;
        if (sm >= c->trace_next_index) return;
        if (c->trace_probes == 0) return;

        trace_probe_t* probe = &c->trace_probes[sm];

        if (packet_type == 3 && packet_subtype == 3) {
            unsigned int counter_value = (unsigned int)probe->ttl;
            if (c->trace_max_ttl > counter_value) {
                c->trace_max_ttl = counter_value;
                if (c->trace_next_ttl > counter_value) {
                    c->trace_next_ttl = 1;
                    c->trace_pass = c->trace_pass + 1;
                }
            }
        }

        probe->reply_time = current_time_ms - probe->time_sent;
        int from_addr = sender_addr[1];   // the sockaddr_in's address (+4)
        probe->icmp_type = packet_type;
        probe->icmp_from = from_addr;
        probe->icmp_code = packet_subtype;
        c->trace_time = current_time_ms;
        c->trace_en_route = 0;
        return;
    }

    switch (packet_type) {
    case 3: {
        if (packet_subtype < 0x10) {
            unsigned int idx = packet_subtype;
            unsigned __int64* counter = &g_rdp_stat->icmp_unreachable[idx];
            (*counter)++;
            connection->stat.icmp_unreachable[idx]++;
        } else {
            unsigned __int64* counter = &g_rdp_stat->icmp_unknown;
            (*counter)++;
            connection->stat.icmp_unknown++;
        }
        break;
    }
    case 4: {
        unsigned __int64* counter = &g_rdp_stat->icmp_source_quench;
        (*counter)++;
        connection->stat.icmp_source_quench++;
        break;
    }
    case 0xb: {
        if (packet_subtype < 2) {
            unsigned int idx = packet_subtype;
            unsigned __int64* counter = &g_rdp_stat->icmp_ttl_expired[idx];
            (*counter)++;
            connection->stat.icmp_ttl_expired[idx]++;
        } else {
            unsigned __int64* counter = &g_rdp_stat->icmp_unknown;
            (*counter)++;
            connection->stat.icmp_unknown++;
        }
        break;
    }
    case 0xc: {
        if (packet_subtype < 2) {
            unsigned int idx = packet_subtype;
            unsigned __int64* counter = &g_rdp_stat->icmp_parameter_problem[idx];
            (*counter)++;
            connection->stat.icmp_parameter_problem[idx]++;
        } else {
            unsigned __int64* counter = &g_rdp_stat->icmp_unknown;
            (*counter)++;
            connection->stat.icmp_unknown++;
        }
        break;
    }
    default:
        return;
    }

    connection_t* co = connection;
    co->rx_icmp_received++;
    co->rx_icmp_type = packet_type;
    co->rx_icmp_code = packet_subtype;
    co->rx_icmp_time = time_get_ms() /* 0x00562fe0 */;
    co->rx_icmp_from = sender_addr[1];   // the sockaddr_in's address (+4)
    if (packet_type == 3 && packet_subtype == 3) {
        tx_abort_connection(connection, 0x30000);   // 0x005603b0
    }
}
#pragma optimize("", on)
