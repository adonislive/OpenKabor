#include <time.h>
#include <stdlib.h>
#include "rdplib.h"

// 0x100390a0 trace_start (the Mac client's name) -- starts a traceroute to the other side; the first one's answers stay in rx_connect_trace. Returns
// 0, 2 without memory, 6 without a connection, 8 without a trace socket, 9 when the last one began less than tx_max_service_outage ago
unsigned int __cdecl trace_start(connection_t* conn)
{
    int result = 0;
    if (conn == 0)
        return 6;

    rdp_t* rdp = conn->cn_rdp;
    if (rdp->trace_socket == -1)
        return 8;

    connhash_lock(&rdp->addr_map, &conn->tx_remote_addr);

    if ((conn->cn_flags & RDP_CONNECTION_FEATURE_TRACEROUTE) && time_get_ms() - conn->trace_start < conn->tx_max_service_outage) {
        result = 9;
    } else if (conn->trace_socket == -1) {
        result = 8;
    } else {
        trace_probe_t* probes = conn->trace_probes;
        if (probes != 0) {
            if (conn->rx_connect_trace == 0) {
                trace_probe_t* saved_probes = (trace_probe_t*)malloc(conn->trace_next_index * sizeof(trace_probe_t));
                conn->rx_connect_trace = saved_probes;
                if (saved_probes == 0) {
                    result = 2;
                } else {
                    memcpy(saved_probes, conn->trace_probes, conn->trace_next_index * sizeof(trace_probe_t));
                    conn->rx_connect_count = conn->trace_next_index;
                    conn->rx_connect_clock = conn->trace_clock;
                }
            } else {
                free(probes);
                conn->trace_probes = 0;
            }
        }

        if (result == 0 && conn->trace_probes == 0) {
            trace_probe_t* new_probes = (trace_probe_t*)malloc(90 * sizeof(trace_probe_t));   // three passes of 30 hops
            conn->trace_probes = new_probes;
            if (new_probes == 0) {
                result = 2;
            }
        }

        if (result == 0) {
            memset(conn->trace_probes, 0, 90 * sizeof(trace_probe_t));

            conn->trace_en_route = 0;

            unsigned int started = time_get_ms();
            conn->trace_start = started;
            conn->trace_time = started;

            time((long*)&conn->trace_clock);

            unsigned int flags = conn->cn_flags;
            flags |= RDP_CONNECTION_FEATURE_TRACEROUTE;
            conn->trace_next_ttl = 1;
            conn->trace_max_ttl = 30;
            conn->trace_pass = 0;
            conn->trace_next_index = 0;
            conn->cn_flags = flags;
        }
    }

    rdp_unlock(conn);
    return result;
}
