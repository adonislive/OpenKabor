
// 0x0055bb30 rdp_unlock
#include <stdlib.h>  // free (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);  // 0x005e313c LeaveCS function pointer global
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);  // 0x005e3138 EnterCS function pointer global
// connhash_subref 0x00561c20 (rdplib.h)
// pqueue_remove_by_link 0x005616b0 (rdplib.h)
// connection_destroy 0x0055e180 (rdplib.h)

typedef void (__stdcall *LeaveCS_t)(void*);

#pragma optimize("t", on)
// 0x0055bb30
void __cdecl rdp_unlock(connection_t* c)
{
    LeaveCS_t pLeave = LeaveCriticalSection; // 0x005e313c
    rdp_t* rdp = c->cn_rdp;
    pLeave(&c->cn_lock);
    int result = (int)connhash_subref(&rdp->addr_map, c);   // 0x00561c20
    if (result) {
        EnterCriticalSection(&rdp->conn_eventq.lock); // 0x005e3138
        pqueue_remove_by_link(&rdp->conn_eventq.q, &((connection_t*)result)->cn_event_queue_link);   // 0x005616b0
        pLeave(&rdp->conn_eventq.lock);
        connection_destroy((connection_t*)(result));   // 0x0055e180
        free((void*)result);  // 0x005c7bed
    }
}
#pragma optimize("", on)
