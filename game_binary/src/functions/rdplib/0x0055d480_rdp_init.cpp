// 0x0055d480 rdp_init
// serial_init 0x005630d0 (rdplib.h)
// connhash_init 0x005618f0 (rdplib.h)
// uthread_init 0x00563b60 (rdplib.h)
// list_init 0x00561d50 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);           // 0x005e31f8 InitializeCriticalSection import slot

extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

typedef void (__stdcall *InitCSFn)(void*);

#pragma optimize("t", on)
// 0x0055d480
void __cdecl rdp_init(rdp_t* r)
{
    int zero = 0;

    r->udp_socket   = -1;
    r->ipx_socket   = -1;
    r->icmp_socket  = -1;
    r->trace_socket = -1;

    r->startup = zero;

    memset(&r->local_udp_addr, 0, sizeof(addr16));
    memset(&r->trace_local_addr, 0, sizeof(addr16));

    r->udp_socket_ttl = zero;
    r->udp_broadcast  = zero;
    r->ipx_broadcast  = zero;

    r->duplicate_bytes_recvd      = zero;
    r->bytes_recvd                = zero;
    r->duplicate_bytes_per_second = zero;

    serial_init(&r->serial);   // 0x005630d0
    connhash_init(&r->addr_map);   // 0x005618f0

    memset(&r->conn_eventq, 0, sizeof(eventq_t));

    r->wake_sent = zero;
    uthread_init(&r->io_thread);   // 0x00563b60
    uthread_init((uthread_t*)&r->receive_semaphore);   // 0x00563b60
    list_init((list_t*)&r->message_rxq);   // 0x00561d50

    InitCSFn pICS = InitializeCriticalSection; // 0x005e31f8
    pICS(&r->message_rxq_mutex);

    list_init((list_t*)&r->external_rxq);   // 0x00561d50

    pICS(&r->external_rxq_mutex);

    r->last_sample = ((int)time_get_ms() /* 0x00562fe0 */);
}
#pragma optimize("s", on)
