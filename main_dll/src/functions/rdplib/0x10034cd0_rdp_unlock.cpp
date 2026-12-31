#include <stdlib.h>
#include "rdplib.h"

// 0x10034cd0 rdp_unlock (the Mac client's name) -- undoes connhash_lock: unlocks the connection and takes its reference off. With the last reference the
// connection is freed
void __cdecl rdp_unlock(connection_t* c)
{
    rdp_t* rdp = c->cn_rdp;
    LeaveCriticalSection(&c->cn_lock);
    connection_t* removed = connhash_subref(&rdp->addr_map, c);
    if (removed) {
        EnterCriticalSection(&rdp->conn_eventq.lock);
        pqueue_remove_by_link(&rdp->conn_eventq.q, &removed->cn_event_queue_link);
        LeaveCriticalSection(&rdp->conn_eventq.lock);
        connection_destroy(removed);
        free(removed);
    }
}
