// 0x0055ba20 rdp_resort
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" int __cdecl memcmp(const void*, const void*, unsigned int);
#pragma intrinsic(memcmp)

// connection_recalc_event_timeout 0x0055e1a0 (rdplib.h)
// pqueue_resort_by_link 0x00561820 (rdplib.h)
// pqueue_peek_head 0x005618d0 (rdplib.h)
extern "C" int  __stdcall htonl(int);   // 0x0056cf7e _htonl@4 (library_names.h:144; WSOCK32 linker stub; this file's types kept)
extern "C" int  __stdcall sendto(unsigned int, const char*, int, int, const void*, int);   // 0x0056cfcc _sendto@24 (library_names.h:157; WSOCK32 linker stub)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);  // 0x005e3138 EnterCriticalSection IAT
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);  // 0x005e313c LeaveCriticalSection IAT


#pragma optimize("t", on)
// 0x0055ba20
void __cdecl rdp_resort(connection_t* c, unsigned int forceUpdate)
{
    timeout_data event_time;
    addr16 localAddr;

    rdp_t* cm = c->cn_rdp;
    connection_recalc_event_timeout(c, &event_time);   // 0x0055e1a0
    void* cs = &cm->conn_eventq.lock;
    EnterCriticalSection(cs); // 0x005e3138
    if (memcmp(&c->cn_event_time, &event_time, sizeof(timeout_data)) != 0) {
        c->cn_event_time = event_time;
        pqueue_resort_by_link(&cm->conn_eventq.q, &c->cn_event_queue_link);   // 0x00561820
        int top = (int)pqueue_peek_head(&cm->conn_eventq.q);   // 0x005618d0
        if ((int)c == top && cm->wake_sent == 0 && forceUpdate != 0) {
            int buf = 0;
            if (cm->udp_socket != -1) {
                localAddr = cm->local_udp_addr;
                localAddr.b = htonl(0x7f000001);   // the sockaddr_in address (+4): 127.0.0.1 // 0x0056cf7e
                sendto((unsigned int)cm->udp_socket, (const char*)&buf, 4, 0, (const void*)&localAddr, 0x10);   // 0x0056cfcc
            } else {
                unsigned int socket = (unsigned int)cm->ipx_socket;
                if (socket != 0xffffffff) {
                    sendto(socket, (const char*)&buf, 4, 0, (const void*)&cm->local_ipx_addr, 0xe);   // 0x0056cfcc
                }
            }
            cm->wake_sent = 1;
        }
    }
    LeaveCriticalSection(cs); // 0x005e313c
}
#pragma optimize("", on)
