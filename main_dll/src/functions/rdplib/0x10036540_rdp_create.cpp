#include "rdplib.h"
#include <stdlib.h>
#include <string.h>

// 0x10036540 rdp_create (the Mac client's name) -- makes a domain: a UDP socket on port, an IPX one or both (socket_flags: RDP_CREATE_...), and its
// thread. connections: 1 for a single one, otherwise the table gets 2048 bins. Returns 0, or 1, 2, 3, 0xa or 0xb (rdplib.h) with out_rdp 0.
// Mistake of the DLL: without memory for the domain the clean-up writes through a null pointer
unsigned int __cdecl rdp_create(rdp_t** out_rdp, unsigned short port, unsigned int connections, unsigned int socket_flags)
{
    int addr_length;
    int socket_option_value;
    int protocol_id;
    int option_length;
    WSADATA wsa_data;

    int result;
    rdp_t* rdp;
    protoent* proto;

    *out_rdp = 0;
    rdp = (rdp_t*)malloc(sizeof(rdp_t));
    if (rdp == 0) {
        result = 2;
        goto done;
    }
    rdp_init(rdp);
    if (WSAStartup(0x101, &wsa_data) != 0) {
        result = 1;
        goto done;
    }
    rdp->startup = 1;

    {
        int local_port = g_next_local_port;   // 0x10059c60
        ++*(unsigned short*)&g_next_local_port;   // 0x10059c60  only the low word, as the DLL does it
        result = serial_create(&rdp->serial, local_port);
        if (result != 0) goto done;
        serial_set_time_next_recv(&rdp->serial, time_get_ms());
    }

    result = connhash_create(&rdp->addr_map, connections == 1 ? 1 : 12);   // 1 bin, or 2048
    if (result != 0) goto done;
    result = eventq_create(&rdp->conn_eventq, connections * 2);
    if (result != 0) goto done;
    result = usemaphore_create(&rdp->receive_semaphore);
    if (result != 0) goto done;

    proto = getprotobyname("udp");
    protocol_id = proto == 0 ? IPPROTO_UDP : proto->p_proto;

    if ((socket_flags & RDP_CREATE_REQUIRE_IPV4) != 0 || (socket_flags & RDP_CREATE_ATTEMPT_BOTH) != 0)
        rdp->udp_socket = socket(AF_INET, SOCK_DGRAM, protocol_id);
    if ((socket_flags & RDP_CREATE_REQUIRE_IPV4) != 0 && rdp->udp_socket == -1) {
        result = 0xa;
        goto done;
    }
    if ((socket_flags & RDP_CREATE_REQUIRE_IPX) != 0 || (socket_flags & RDP_CREATE_ATTEMPT_BOTH) != 0)
        rdp->ipx_socket = socket(AF_IPX, SOCK_DGRAM, 1000);   // NSPROTO_IPX
    if ((socket_flags & RDP_CREATE_REQUIRE_IPX) != 0 && rdp->ipx_socket == -1) {
        result = 0xa;
        goto done;
    }

    if (rdp->udp_socket != -1) {
        memset(&rdp->local_udp_addr, 0, sizeof(rdp->local_udp_addr));
        rdp->local_udp_addr.sin_family = AF_INET;
        rdp->local_udp_addr.sin_port = htons(port);
        if (bind(rdp->udp_socket, (sockaddr*)&rdp->local_udp_addr, sizeof(rdp->local_udp_addr)) == -1) {
            if (WSAGetLastError() == WSAEADDRINUSE) result = 0xb;
            else result = 1;
            goto done;
        }
        socket_option_value = 1;
        rdp->udp_broadcast = (setsockopt(rdp->udp_socket, SOL_SOCKET, SO_BROADCAST, (char*)&socket_option_value, 4) == 0);
        addr_length = sizeof(sockaddr_in);
        if (getsockname(rdp->udp_socket, (sockaddr*)&rdp->local_udp_addr, &addr_length) == -1) {
            result = 1;
            goto done;
        }
        result = disable_blocking(rdp->udp_socket);
        if (result != 0) goto done;

        proto = getprotobyname("icmp");
        rdp->icmp_socket = socket(AF_INET, SOCK_RAW, proto == 0 ? IPPROTO_ICMP : proto->p_proto);
        if (rdp->icmp_socket == -1) {   // then on without it and without the trace socket
            net_strerror(WSAGetLastError());
        } else {
            sockaddr_in icmp_addr;

            result = disable_blocking(rdp->icmp_socket);
            if (result != 0) goto done;
            memset(&icmp_addr, 0, sizeof(icmp_addr));
            icmp_addr.sin_family = AF_INET;
            icmp_addr.sin_port = 0;
            if (bind(rdp->icmp_socket, (sockaddr*)&icmp_addr, sizeof(icmp_addr)) == -1) {
                result = 1;
                goto done;
            }

            rdp->trace_socket = socket(AF_INET, SOCK_DGRAM, protocol_id);
            if (rdp->trace_socket == -1) {
                result = 1;
                goto done;
            }
            memset(&rdp->trace_local_addr, 0, sizeof(rdp->trace_local_addr));
            rdp->trace_local_addr.sin_family = AF_INET;
            if (bind(rdp->trace_socket, (sockaddr*)&rdp->trace_local_addr, sizeof(rdp->trace_local_addr)) == -1) {
                result = 1;
                goto done;
            }
            addr_length = sizeof(sockaddr_in);
            if (getsockname(rdp->trace_socket, (sockaddr*)&rdp->trace_local_addr, &addr_length) == -1) {
                result = 1;
                goto done;
            }
            result = disable_blocking(rdp->trace_socket);
            if (result != 0) goto done;

            // the trace socket's TTL is read and set once; where Winsock doesn't know IP_TTL, the socket is closed
            option_length = 4;
            if (getsockopt(rdp->trace_socket, IPPROTO_IP, IP_TTL, (char*)&rdp->udp_socket_ttl, &option_length) != 0) {
                if (WSAGetLastError() == WSAENOPROTOOPT) {
                    closesocket(rdp->trace_socket);
                    rdp->trace_socket = -1;
                } else {
                    net_strerror(WSAGetLastError());
                    result = 1;
                    goto done;
                }
            }
            if (rdp->trace_socket != -1 &&
                setsockopt(rdp->trace_socket, IPPROTO_IP, IP_TTL, (char*)&rdp->udp_socket_ttl, 4) != 0) {
                if (WSAGetLastError() == WSAENOPROTOOPT) {
                    closesocket(rdp->trace_socket);
                    rdp->trace_socket = -1;
                } else {
                    net_strerror(WSAGetLastError());
                    result = 1;
                    goto done;
                }
            }
        }
    }

    if (rdp->ipx_socket != -1) {
        sockaddr_ipx ipx_addr;
        memset(&ipx_addr, 0, sizeof(sockaddr_ipx));
        ipx_addr.sa_family = AF_IPX;
        ipx_addr.sa_socket = port;
        if (bind(rdp->ipx_socket, (sockaddr*)&ipx_addr, sizeof(ipx_addr)) == -1) {
            if (WSAGetLastError() == WSAEADDRINUSE) result = 0xb;
            else result = 1;
            goto done;
        }
        socket_option_value = 1;
        rdp->ipx_broadcast = (setsockopt(rdp->ipx_socket, SOL_SOCKET, SO_BROADCAST, (char*)&socket_option_value, 4) == 0);
        addr_length = sizeof(sockaddr_ipx);
        if (getsockname(rdp->ipx_socket, (sockaddr*)&rdp->local_ipx_addr, &addr_length) == -1) {
            result = 1;
            goto done;
        }
        result = disable_blocking(rdp->ipx_socket);
        if (result != 0) goto done;
    }

    rdp->encrypt = (socket_flags & RDP_CREATE_USE_ENCRYPTION) != 0;
    rdp->crc = (socket_flags & RDP_CREATE_USE_CRC) != 0;
    rdp->io_thread_running = 1;
    result = uthread_create(&rdp->io_thread, rdp_io_thread, rdp);
    if (result != 0) {
        rdp->io_thread_running = 0;
        goto done;
    }
    *out_rdp = rdp;

done:
    if (result != 0) {
        rdp->app_is_waiting_for_exit = 0;
        rdp_destroy_internal(rdp);
    }
    return result;
}
