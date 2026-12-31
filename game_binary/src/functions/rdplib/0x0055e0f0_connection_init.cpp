
// 0x0055e0f0 connection_init
// tx_init 0x0055edc0 (rdplib.h)
// rx_init 0x00562010 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*); // 0x005e31f8 InitializeCriticalSection
#pragma optimize("t", on)
// 0x0055e0f0
void __cdecl connection_init(connection_t* c, rdp_t* mgr, int addrInfo, unsigned int flags) {   // the address stays ours: Mac's and rdp-main2's sockaddr* needs a type in rdplib.h, and that alone builds 0 of 4
    int zero = 0;
    c->cn_rdp = mgr;
    tx_init(c, mgr, (short*)addrInfo);   // 0x0055edc0
    rx_init(c);   // 0x00562010
    c->cn_closed = zero;
    c->cn_delete_time = zero;
    c->cn_accepted = zero;
    c->cn_abort = zero;
    c->cn_app_ptr[0] = (void*)zero;
    c->cn_app_ptr[1] = (void*)zero;
    c->cn_app_ptr[2] = (void*)zero;
    InitializeCriticalSection(&c->cn_lock); // 0x005e31f8
    c->cn_addr_map_link.key = &c->tx_remote_addr;
    c->cn_event_time.time = zero;
    c->cn_event_type = zero;
    c->cn_addr_map_link.item = c;
    c->cn_event_queue_link.item = c;
    c->cn_event_queue_link.key = &c->cn_event_time;
    c->cn_flags = flags;
    c->cn_event_time.infinite = 1;
}
#pragma optimize("s", on)
