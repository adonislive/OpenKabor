// 0x0055dd50 rdp_connect  __cdecl
#include <stdlib.h>  // free (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)

extern "C" unsigned short __stdcall htons(unsigned short);   // 0x0056cf84 _htons@4 (library_names.h:145; WSOCK32 linker stub)
extern "C" unsigned int   __stdcall inet_addr(const char*);   // 0x0056cf78 _inet_addr@4 (library_names.h:143; WSOCK32 linker stub; this file's types kept)
extern "C" int            __stdcall gethostbyname(const char*);   // 0x0056cfb4 _gethostbyname@4 (library_names.h:153; WSOCK32 linker stub; this file's types kept)
// rdp_connection_create_internal 0x0055dbd0 (rdplib.h)
// connhash_subref 0x00561c20 (rdplib.h)
// pqueue_remove_by_link 0x005616b0 (rdplib.h)
// connection_destroy 0x0055e180 (rdplib.h)

extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);  // 0x005e313c LeaveCriticalSection (via __imp__)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);  // 0x005e3138 EnterCriticalSection (via __imp__)

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

// label: Winsock's sockaddr_in and hostent, declared here because the build declares its Winsock calls itself
// (library_names.h) and includes no <windows.h>; <winsock.h> brings <windows.h> in (measured on UdpManager's
// ActualSendHelper: the same code, plus a uuid.lib defaultlib in the object).
struct SockAddr_rdp {   // Winsock's sockaddr_in
    short sin_family;           // +0
    unsigned short sin_port;    // +2
    unsigned int sin_addr;      // +4
    unsigned int sin_zero[2];   // +8
};
struct hostent_n {   // Winsock's hostent
    char* h_name;
    char** h_aliases;
    short h_addrtype;
    short h_length;
    char** h_addr_list;
};

#pragma optimize("t", on)
// 0x0055dd50
unsigned int __cdecl rdp_connect(rdp_t* rdp_world_handle, connection_t** connection_handle_out, char* hostname_or_ip, unsigned short port, unsigned int connection_flags)
{
    SockAddr_rdp sa;
    memset(&sa, 0, 0x10);
    sa.sin_family = 2;
    sa.sin_port = htons((unsigned short)port);   // 0x0056cf84
    sa.sin_addr = inet_addr(hostname_or_ip);   // 0x0056cf78
    if (sa.sin_addr == 0xffffffff) {
        hostent_n* he = (hostent_n*)gethostbyname(hostname_or_ip);   // 0x0056cfb4
        if (!he)
            return 0xc;
        sa.sin_addr = *(unsigned int*)*he->h_addr_list;
    }

    g_rdp_stat->connection_requests++;

    int connObj;
    int connection_result = rdp_connection_create_internal(rdp_world_handle, (connection_t**)&connObj, (short*)(&sa), connection_flags);   // 0x0055dbd0
    if (!connection_result) {
        ((connection_t*)connObj)->cn_accepted = 1;
        int connectionHandle = connObj;
        connection_t* c = (connection_t*)connObj;
        rdp_t* rdp = c->cn_rdp;
        LeaveCriticalSection(&c->cn_lock); // 0x005e313c
        int connection_object = (int)connhash_subref(&rdp->addr_map, (connection_t*)((void*)connectionHandle));   // 0x00561c20
        if (connection_object) {
            void* cs = &rdp->conn_eventq.lock;
            EnterCriticalSection(cs); // 0x005e3138
            pqueue_remove_by_link(&rdp->conn_eventq.q, &((connection_t*)connection_object)->cn_event_queue_link);   // 0x005616b0
            LeaveCriticalSection(cs); // 0x005e313c
            connection_destroy((connection_t*)((void*)connection_object));   // 0x0055e180
            free((void*)connection_object);  // 0x005c7bed
        }
        *connection_handle_out = (connection_t*)connObj;
    }
    return connection_result;
}
#pragma optimize("", on)
