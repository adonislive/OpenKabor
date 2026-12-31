#include "rdplib.h"
#include <stdlib.h>
#include <string.h>

// rdp_unlock (0x10034cd0), expanded here (our name)
static __inline void unlock_connection(connection_t* c)
{
    rdp_t* rdp = c->cn_rdp;
    LeaveCriticalSection(&c->cn_lock);
    c = connhash_subref(&rdp->addr_map, c);
    if (c) {
        EnterCriticalSection(&rdp->conn_eventq.lock);
        pqueue_remove_by_link(&rdp->conn_eventq.q, &c->cn_event_queue_link);
        LeaveCriticalSection(&rdp->conn_eventq.lock);
        connection_destroy(c);
        free(c);
    }
}

// 0x10036d60 rdp_connect (the Mac client's name) -- makes a connection to host, a name or an IP address, and port. Nothing is sent before the first
// message. Returns 0, 0xb when there is one already, 0xc when the host isn't found, or rdp_connection_create_internal's error
unsigned int __cdecl rdp_connect(rdp_t* rdp, connection_t** connection_out, char* host, unsigned int port, unsigned int flags)
{
    sockaddr_in address;
    unsigned int result;

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons((unsigned short)port);
    address.sin_addr.s_addr = inet_addr(host);
    if (address.sin_addr.s_addr == INADDR_NONE) {
        hostent* host_entry = gethostbyname(host);
        if (!host_entry)
            return 0xc;
        address.sin_addr = *(in_addr*)*host_entry->h_addr_list;
    }
    connection_t* c = connhash_lock(&rdp->addr_map, &address);
    if (c) {
        result = 0xb;
        unlock_connection(c);
    } else {
        g_rdp_stat->connection_requests++;   // 0x1005aacc
        result = rdp_connection_create_internal(rdp, &c, (sockaddr*)&address, flags);
        if (!result) {
            c->cn_accepted = 1;
            unlock_connection(c);
            *connection_out = c;
        }
    }
    return result;
}
