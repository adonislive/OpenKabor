// COMPILE_FLAGS: /Og /Oy
// 0x00560dd0 trace_start

#include <time.h>  // time (the real C runtime header)
#include <stdlib.h>  // free, malloc (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// connhash_lock 0x00561ab0 (rdplib.h)
// rdp_unlock 0x0055bb30 (rdplib.h)

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memcpy, memset)

// 0x00560dd0
unsigned int __cdecl trace_start(connection_t* conn)
{
    int result = 0;
    if ((int)conn == result)
        return 6;

    connection_t* c = conn;
    rdp_t* server = c->cn_rdp;
    if (server->trace_socket == -1)
        return 8;

    connhash_lock(&server->addr_map, (void*)&c->tx_remote_addr);   // 0x00561ab0

    if ((unsigned char)c->cn_flags & 2) {   // a traceroute already running
        unsigned int now = ((int)time_get_ms() /* 0x00562fe0 */);
        if (now - c->trace_start < c->tx_max_service_outage) {
            result = 9;
            goto unlock_ret;
        }
    }

    if (c->trace_socket == -1) {
        result = 8;
        goto unlock_ret;
    }

    {
        int probes = (int)c->trace_probes;
        if (probes != result) {
            if ((int)c->rx_connect_trace == result) {   // keep the first trace
                int dest = (int)malloc(c->trace_next_index * sizeof(trace_probe_t));  // 0x005c8414
                c->rx_connect_trace = (trace_probe_t*)dest;
                if (dest == result) {
                    result = 2;
                    goto unlock_ret;
                }
                memcpy((void*)dest, c->trace_probes, c->trace_next_index * sizeof(trace_probe_t));
                c->rx_connect_count = c->trace_next_index;
                c->rx_connect_clock = c->trace_clock;
            } else {
                free((void*)probes);  // 0x005c7bed
                c->trace_probes = (trace_probe_t*)result;
            }
        }
    }

    if ((int)c->trace_probes == result) {
        int buf = (int)malloc(0x5a0);  // 90 trace_probe_t // 0x005c8414
        c->trace_probes = (trace_probe_t*)buf;
        if (buf == result) {
            result = 2;
            goto unlock_ret;
        }
    }

    memset(c->trace_probes, 0, 0x5a0);

    c->trace_en_route = result;

    {
        unsigned int t = ((int)time_get_ms() /* 0x00562fe0 */);
        c->trace_start = t;
        c->trace_time = t;

        time((long*)&c->trace_clock);  // 0x005c664d

        unsigned int flags = c->cn_flags;
        flags |= 2;   // traceroute
        c->trace_next_ttl = 1;
        c->trace_max_ttl = 0x1e;
        c->trace_pass = result;
        c->trace_next_index = result;
        c->cn_flags = flags;
    }

unlock_ret:
    rdp_unlock(conn);   // 0x0055bb30
    return result;
}
