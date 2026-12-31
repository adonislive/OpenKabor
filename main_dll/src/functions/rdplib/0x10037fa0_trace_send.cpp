#include "rdplib.h"

// 0x10037fa0 trace_send (the Mac client's name) -- sends the next packet of a traceroute, one byte with its place in trace_probes, with the TTL whose
// turn it is, and sets the socket's own TTL again. Returns 0, or setsockopt's -1, which ends the traceroute
unsigned int __cdecl trace_send(connection_t* c)
{

    int index = c->trace_next_index;
    trace_probe_t* probe = c->trace_probes + index;

    probe->time_sent = time_get_ms();

    probe->ttl = (unsigned char)c->trace_next_ttl;

    unsigned char index_byte = (unsigned char)c->trace_next_index;
    unsigned char packet;

    int ttl_error;
    {
        int ttl = probe->ttl;
        int trace_socket = c->trace_socket;
        packet = index_byte;
        ttl_error = setsockopt(trace_socket, IPPROTO_IP, IP_TTL, (char*)&ttl, 4);
    }
    if (ttl_error != 0) {
        net_strerror(WSAGetLastError());
        c->trace_pass = 3;
        return ttl_error;
    }

    int trace_socket = c->trace_socket;
    int one = 1;
    sockaddr* address = &c->trace_remote_addr;

    int sent = sendto(trace_socket, (char*)&packet, one, 0, address, sizeof(sockaddr));
    if (sent == one) {

        // Through a pointer, because the fields' own names give other bytes: [0] is trace_next_ttl, [1] trace_max_ttl, [2] trace_pass,
        // [3] trace_next_index and [-4] trace_en_route.
        unsigned int* nextTtl = &c->trace_next_ttl;
        unsigned int maxTtl = nextTtl[1];
        nextTtl[0] = nextTtl[0] + 1;
        if (nextTtl[0] > maxTtl) {
            nextTtl[0] = one;
            nextTtl[2] = nextTtl[2] + 1;
        }
        nextTtl[3] = c->trace_next_index + 1;
        nextTtl[-4] = one;
        c->trace_time = time_get_ms();
    } else {
        net_strerror(WSAGetLastError());
        memset(probe, 0, sizeof(trace_probe_t));
    }

    int result;
    {
        trace_socket = c->trace_socket;
        result = setsockopt(trace_socket, IPPROTO_IP, IP_TTL, (char*)&c->trace_udp_ttl, 4);
    }
    if (result != 0) {
        net_strerror(WSAGetLastError());
        c->trace_pass = 3;
    }
    return result;
}
