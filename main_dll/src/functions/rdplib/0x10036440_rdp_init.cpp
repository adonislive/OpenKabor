#include "rdplib.h"
#include <string.h>

// 0x10036440 rdp_init (the Mac client's name) -- sets up a domain without sockets, connections and messages
void __cdecl rdp_init(rdp_t* rdp)
{
    rdp->startup = 0;
    rdp->udp_socket = -1;
    rdp->ipx_socket = -1;
    rdp->icmp_socket = -1;
    rdp->trace_socket = -1;
    memset(&rdp->local_udp_addr, 0, sizeof(rdp->local_udp_addr));
    memset(&rdp->trace_local_addr, 0, sizeof(rdp->trace_local_addr));
    rdp->udp_socket_ttl = 0;
    rdp->udp_broadcast = 0;
    rdp->ipx_broadcast = 0;
    rdp->open_count = 0;
    rdp->open_count_max = -1;
    rdp->duplicate_bytes_recvd = 0;
    rdp->bytes_recvd = 0;
    rdp->duplicate_bytes_per_second = 0;
    serial_init(&rdp->serial);
    connhash_init(&rdp->addr_map);
    memset(&rdp->conn_eventq, 0, sizeof(rdp->conn_eventq));
    rdp->wake_sent = 0;
    uthread_init(&rdp->io_thread);
    uthread_init((uthread_t*)&rdp->receive_semaphore);   // usemaphore_init: the DLL has one copy for both
    list_init(&rdp->message_rxq.list, 0, 0, 0);
    InitializeCriticalSection(&rdp->message_rxq_mutex);
    list_init(&rdp->external_rxq.list, 0, 0, 0);
    InitializeCriticalSection(&rdp->external_rxq_mutex);
    InitializeCriticalSection(&rdp->open_count_mutex);
    rdp->last_sample = time_get_ms();
}
