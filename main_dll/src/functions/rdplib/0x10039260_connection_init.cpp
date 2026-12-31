#include "rdplib.h"

// 0x10039260 connection_init (the Mac client's name) -- sets up a new connection to address; nothing is sent. flags: RDP_CONNECTION_FEATURE_...
void __cdecl connection_init(connection_t* c, rdp_t* rdp, sockaddr* address, unsigned int flags)
{
    c->cn_rdp = rdp;
    tx_init(c, rdp, address);
    rx_init(c);
    c->cn_closed = 0;
    c->cn_delete_time = 0;
    c->cn_accepted = 0;
    c->cn_abort = 0;
    c->cn_app_ptr[0] = 0;
    c->cn_app_ptr[1] = 0;
    c->cn_app_ptr[2] = 0;
    InitializeCriticalSection(&c->cn_lock);
    c->cn_event_time.time = 0;
    c->cn_event_queue_link.key = &c->cn_event_time;
    c->cn_event_type = CONNECTION_EVENT_NONE;
    c->cn_event_time.infinite = 1;
    c->cn_event_queue_link.item = c;
    c->cn_flags = flags;
}
