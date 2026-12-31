#include "rdplib.h"
#include <stdio.h>
#include <stdlib.h>

// format_sockaddr (0x10036b00), expanded here (our name)
static __inline void address_to_string(char* output, sockaddr* address)
{
    char nodebuf[16];
    char netbuf[16];
    switch (address->sa_family) {
    case AF_INET:
        sprintf(output, "AF_INET %s:%u", inet_ntoa(((sockaddr_in*)address)->sin_addr), (unsigned)ntohs(((sockaddr_in*)address)->sin_port));
        break;
    case AF_IPX:
        sprintf(output, "AF_IPX %s:%s:%u", nodebuf, netbuf, ((sockaddr_ipx*)address)->sa_socket);
        break;
    case AF_COMPORT:   // a serial line
        sprintf(output, "AF_COMPORT %u", ((sockaddr_com*)address)->scom_port);
        break;
    default:
        sprintf(output, "unknown address family (%u)", address->sa_family);
        break;
    }
}

// 0x10036bb0 rdp_connection_create_internal (the Mac client's name) -- makes a connection to address, puts it into addr_map and conn_eventq, and locks
// it; connection_out gets it. flags: 0 or RDP_CONNECTION_FEATURE_KEEPALIVE. Returns 0, 2 without memory, 6 for other flags, 0xd when there are
// open_count_max already
unsigned int __cdecl rdp_connection_create_internal(rdp_t* rdp, connection_t** connection_out, sockaddr* address, unsigned int flags)
{
    connection_t* c = 0;
    unsigned int result;

    if (rdp->open_count >= rdp->open_count_max) {
        result = 0xd;
    } else if (flags & ~RDP_CONNECTION_FEATURE_KEEPALIVE) {
        result = 6;
    } else if ((c = (connection_t*)malloc(sizeof(connection_t))) == 0) {
        result = 2;
    } else {
        connection_init(c, rdp, address, flags);
        result = connection_create(c);
        if (result == 0) {
            char address_string[64];   // written and never read
            address_to_string(address_string, &c->tx_remote_addr);
            EnterCriticalSection(&rdp->conn_eventq.lock);
            pqueue_insert(&rdp->conn_eventq.q, &c->cn_event_queue_link);
            connhash_insert(&rdp->addr_map, c);
            LeaveCriticalSection(&rdp->conn_eventq.lock);
            connhash_lock(&c->cn_rdp->addr_map, &c->tx_remote_addr);
            EnterCriticalSection(&rdp->open_count_mutex);
            rdp->open_count++;
            LeaveCriticalSection(&rdp->open_count_mutex);
            *connection_out = c;
        }
    }
    if (result != 0 && c != 0) {
        connection_destroy(c);
        free(c);
    }
    return result;
}
