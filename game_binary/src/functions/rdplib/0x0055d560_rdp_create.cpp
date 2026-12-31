#include <stdlib.h>  // malloc (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x0055d560 rdp_create


// rdp_init 0x0055d480 (rdplib.h)
extern "C" int   __stdcall WSAStartup(int, void*);   // 0x0056cfa2 _WSAStartup@8 (library_names.h:150; WSOCK32 linker stub; this file's types kept)
// serial_create 0x00563120 (rdplib.h)
// serial_set_time_next_recv 0x005639c0 (rdplib.h)
// connhash_create 0x00561990 (rdplib.h)
// eventq_create 0x00563be0 (rdplib.h)
// usemaphore_create 0x00561cd0 (rdplib.h)
extern "C" char* __stdcall getprotobyname(char*);   // 0x0056cfe4 _getprotobyname@4 (library_names.h:161; WSOCK32 linker stub; this file's types kept)
extern "C" int   __stdcall socket(int, int, int);   // 0x0056cf9c _socket@12 (library_names.h:149; WSOCK32 linker stub; this file's types kept)
extern "C" unsigned short __stdcall htons(unsigned short);   // 0x0056cf84 _htons@4 (library_names.h:145; WSOCK32 linker stub)
extern "C" int   __stdcall bind(int, void*, int);   // 0x0056cf72 _bind@12 (library_names.h:142; WSOCK32 linker stub; this file's types kept)
extern "C" int   __stdcall WSAGetLastError();   // 0x0056cfc0 _WSAGetLastError@0 (library_names.h:155; WSOCK32 linker stub)
extern "C" int   __stdcall setsockopt(int, int, int, char*, int);   // 0x0056cf90 _setsockopt@20 (library_names.h:147; WSOCK32 linker stub; this file's types kept)
extern "C" int   __stdcall getsockname(int, void*, int*);   // 0x0056cfba _getsockname@12 (library_names.h:154; WSOCK32 linker stub; this file's types kept)
// disable_blocking 0x00564030 (rdplib.h)
// net_strerror 0x00563cc0 (rdplib.h)
extern "C" int   __stdcall getsockopt(int, int, int, char*, int*);   // 0x0056cf8a _getsockopt@20 (library_names.h:146; WSOCK32 linker stub; this file's types kept)
extern "C" int   __stdcall closesocket(int);   // 0x0056cfae _closesocket@4 (library_names.h:152; WSOCK32 linker stub; this file's types kept)
// rdp_destroy_internal 0x0055ca10 (rdplib.h)
// uthread_create 0x00563b90 (rdplib.h)

// label: Winsock's sockaddr_in and protoent, declared here because the build declares its Winsock calls itself
// (library_names.h) and includes no <windows.h>; <winsock.h> brings <windows.h> in (measured on UdpManager's
// ActualSendHelper: the same code, plus a uuid.lib defaultlib in the object).
struct SockAddr_rdp {   // Winsock's sockaddr_in
    unsigned short sin_family;  // +0
    unsigned short sin_port;    // +2
    unsigned int sin_addr;      // +4
    unsigned int sin_zero[2];   // +8
};
struct protoent_n {   // Winsock's protoent
    char* p_name;
    char** p_aliases;
    short p_proto;
};

extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

#pragma optimize("t", on)
// 0x0055d560
unsigned int __cdecl rdp_create(rdp_t** out_rdp, unsigned short port, unsigned int connection_type, unsigned int socket_flags)
{
    int addr_length;
    int socket_option_value;
    int protocol_id;
    int option_length;
    char wsa_data[0x190];

    int result;
    rdp_t* rdp;
    char* proto;
    int flags;
    int socket_handle;
    int socket_handle2;
    int hash_size;

    while (1) {

    *out_rdp = 0;
    rdp = (rdp_t*)malloc(sizeof(rdp_t));  // 0x005c8414
    if (rdp == 0) {
        result = 2;
        goto cleanup;
    }
    rdp_init(rdp);   // 0x0055d480
    if (WSAStartup(0x101, wsa_data) != 0) goto fail1;   // 0x0056cfa2
    rdp->startup = 1;

    {
        serial_t* queue = &rdp->serial;
        int counter = g_next_local_port;
        ++*(unsigned short*)&g_next_local_port;   // the low word only
        result = serial_create(queue, counter);   // 0x00563120
        if (result != 0) goto cleanup;
        serial_set_time_next_recv(queue, ((int)time_get_ms() /* 0x00562fe0 */));
    }

    result = connhash_create(&rdp->addr_map, (connection_type != 1 ? 0xb : 0) + 1);   // 0x00561990
    if (result != 0 ||
        (result = eventq_create(&rdp->conn_eventq, connection_type * 2)) != 0 ||   // 0x00563be0
        (result = usemaphore_create(&rdp->receive_semaphore)) != 0)   // 0x00561cd0
        goto cleanup;

    proto = getprotobyname("udp");   // 0x0056cfe4; 0x006267ec
    if (proto == 0) protocol_id = 0x11;
    else protocol_id = ((protoent_n*)proto)->p_proto;

    if ((socket_flags & 2) != 0 || (socket_flags & 1) != 0) {
        socket_handle = socket(2, 2, protocol_id);   // 0x0056cf9c
        rdp->udp_socket = socket_handle;
    }
    if ((socket_flags & 2) != 0 && rdp->udp_socket == -1) {
        result = 10;
        goto cleanup;
    }
    if ((socket_flags & 4) != 0 || (socket_flags & 1) != 0) {
        socket_handle2 = socket(6, 2, 1000);   // 0x0056cf9c
        rdp->ipx_socket = socket_handle2;
    }
    if ((socket_flags & 4) != 0 && rdp->ipx_socket == -1) {
        result = 10;
        goto cleanup;
    }

    if (rdp->udp_socket == -1) goto ipx_setup;

    memset(&rdp->local_udp_addr, 0, 0x10);
    ((SockAddr_rdp*)&rdp->local_udp_addr)->sin_family = 2;
    ((SockAddr_rdp*)&rdp->local_udp_addr)->sin_port = htons(port);   // 0x0056cf84
    if (bind(rdp->udp_socket, &rdp->local_udp_addr, 0x10) == -1) {   // 0x0056cf72
        result = (WSAGetLastError() - 0x2740 ? 0xfffffff6 : 0) + 0xb;   // 0x0056cfc0
        goto cleanup;
    }
    socket_option_value = 1;
    rdp->udp_broadcast = (setsockopt(rdp->udp_socket, 0xffff, 0x20, (char*)&socket_option_value, 4) == 0);   // 0x0056cf90
    addr_length = 0x10;
    if (getsockname(rdp->udp_socket, &rdp->local_udp_addr, &addr_length) == -1) goto fail1;   // 0x0056cfba
    result = disable_blocking(rdp->udp_socket);   // 0x00564030
    if (result != 0) goto cleanup;

    proto = getprotobyname("icmp");   // 0x0056cfe4; 0x006267e4
    socket_handle = socket(2, 3, proto == 0 ? 1 : ((protoent_n*)proto)->p_proto);   // 0x0056cf9c
    rdp->icmp_socket = socket_handle;
    if (socket_handle == -1) {
        net_strerror(WSAGetLastError());   // 0x0056cfc0
        goto ipx_setup;
    }
    result = disable_blocking(socket_handle);   // 0x00564030
    if (result != 0) goto cleanup;

    {
        SockAddr_rdp icmp_addr;
        memset(&icmp_addr, 0, 0x10);
        icmp_addr.sin_family = 2;
        icmp_addr.sin_port = 0;
        if (bind(rdp->icmp_socket, &icmp_addr, 0x10) == -1) goto fail1;   // 0x0056cf72
    }

    rdp->trace_socket = socket(2, 2, protocol_id);   // 0x0056cf9c
    if (rdp->trace_socket != -1) {

    memset(&rdp->trace_local_addr, 0, 0x10);
    ((SockAddr_rdp*)&rdp->trace_local_addr)->sin_family = 2;
    if (bind(rdp->trace_socket, &rdp->trace_local_addr, 0x10) != -1) {   // 0x0056cf72

    addr_length = 0x10;
    if (getsockname(rdp->trace_socket, &rdp->trace_local_addr, &addr_length) != -1) {   // 0x0056cfba

    result = disable_blocking(rdp->trace_socket);   // 0x00564030
    if (result != 0) goto cleanup;

    option_length = 4;
    if (getsockopt(rdp->trace_socket, 0, 7, (char*)&rdp->udp_socket_ttl, &option_length) == 0) {   // 0x0056cf8a

site2:
    if (rdp->trace_socket != -1 &&
        setsockopt(rdp->trace_socket, 0, 7, (char*)&rdp->udp_socket_ttl, 4) != 0) {   // 0x0056cf90
        if (WSAGetLastError() != 0x273a) goto err_winsock;   // 0x0056cfc0
        closesocket(rdp->trace_socket);   // 0x0056cfae
        rdp->trace_socket = -1;
    }

ipx_setup:
    flags = rdp->ipx_socket;
    if (flags != -1) {
        sockaddr_ipx ipx_addr;
        memset(&ipx_addr, 0, sizeof(sockaddr_ipx));
        ipx_addr.sa_family = 6;
        ipx_addr.sa_socket = port;
        if (bind(flags, &ipx_addr, 0xe) == -1) {   // 0x0056cf72
            result = (WSAGetLastError() - 0x2740 ? 0xfffffff6 : 0) + 0xb;   // 0x0056cfc0
            goto cleanup;
        }
        goto ipx_rest;
    }
    goto thread_start;

    }

    if (WSAGetLastError() == 0x273a) {   // 0x0056cfc0
        closesocket(rdp->trace_socket);   // 0x0056cfae
        rdp->trace_socket = -1;
        goto site2;
    }

err_winsock:
    net_strerror(WSAGetLastError());   // 0x0056cfc0

    }
    }
    }

    goto fail1;

    }

    while (1) {

ipx_rest:
    result = 1;
    socket_option_value = 1;
    rdp->ipx_broadcast = (setsockopt(rdp->ipx_socket, 0xffff, 0x20, (char*)&socket_option_value, 4) == 0);   // 0x0056cf90
    addr_length = 0xe;
    if (getsockname(rdp->ipx_socket, &rdp->local_ipx_addr, &addr_length) == -1) goto cleanup;   // 0x0056cfba
    result = disable_blocking(rdp->ipx_socket);   // 0x00564030
    if (result != 0) goto cleanup;
    goto thread_start;

thread_start:
    rdp->encrypt = socket_flags >> 0x1f;
    rdp->crc = (socket_flags >> 0x1e) & 1;
    rdp->io_thread_running = 1;
    result = uthread_create(&rdp->io_thread, rdp_io_thread, (void*)rdp);   // 0x00563b90; 0x0055cb80 rdp_io_thread, by symbol
    if (result != 0) {
        rdp->io_thread_running = 0;
        goto cleanup;
    }

    *out_rdp = rdp;
    goto done;

    }

fail1:
    result = 1;
cleanup:
    rdp->app_is_waiting_for_exit = 0;
    rdp_destroy_internal(rdp);   // 0x0055ca10
done:
    return result;
}
