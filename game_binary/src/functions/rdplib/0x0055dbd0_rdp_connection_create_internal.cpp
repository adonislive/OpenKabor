// 0x0055dbd0 rdp_connection_create_internal. Source shape: the flags-check early exit ALSO
// goes through the shared cleanup (`conn` initialised 0 at the top), making the cleanup a
// 3-predecessor merge. The flags edge specialises to the bare `mov eax,6` epilogue the original
// has at +0x12.
#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // free, malloc (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*); // 0x005e3138 EnterCriticalSection
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*); // 0x005e313c LeaveCriticalSection

// connection_init 0x0055e0f0 (rdplib.h)
// connection_create 0x0055e160 (rdplib.h)
extern "C" unsigned short __stdcall ntohs(unsigned short);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub)
extern "C" char* __stdcall inet_ntoa(int);   // 0x0056cf6c _inet_ntoa@4 (library_names.h:141; WSOCK32 linker stub; this file's types kept)
// pqueue_insert 0x00561600 (rdplib.h)
// connhash_insert 0x00561bc0 (rdplib.h)
// connhash_lock 0x00561ab0 (rdplib.h)
// connection_destroy 0x0055e180 (rdplib.h)

#pragma optimize("t", on)
// 0x0055dbd0
unsigned int __cdecl rdp_connection_create_internal(rdp_t* rdp, connection_t** outConnectionPtr, short* addressInfo, unsigned int connectionFlags)   // the address stays short*: rdp-main2's sockaddr* needs a type in rdplib.h, and that alone builds 0 of 4
{
    int result;
    void* conn = 0;

    if ((connectionFlags & 0xfffffffe) != 0) { result = 6; if (conn != 0) { connection_destroy((connection_t*)(conn)); free(conn); } return result; }  // 0x0055e180; 0x005c7bed

    conn = malloc(sizeof(connection_t));  // 0x005c8414
    if (conn == 0) { result = 2; goto cleanup; }

    connection_init((connection_t*)conn, rdp, (int)(addressInfo), connectionFlags);   // 0x0055e0f0
    connectionFlags = connection_create((connection_t*)conn);   // 0x0055e160
    if (connectionFlags == 0) {
        int rv;
        char addressString[64];
        char tmp1[16];
        char tmp2[16];
        short* af_data = (short*)&((connection_t*)conn)->tx_remote_addr;
        int af = (unsigned short)((sockaddr_ipx*)af_data)->sa_family;   // every address starts with its family
        switch (af) {
            case 2:   // label: IPv4, read as a sockaddr_in (port at +2, address at +4); rdplib.h has no sockaddr_in (no <winsock.h>)
                sprintf(addressString, "AF_INET %s:%u",  // 0x005c5f6c; 0x006266fc
                             inet_ntoa(*(int*)(af_data + 2)),   // 0x0056cf6c
                             (unsigned)ntohs(*(unsigned short*)(af_data + 1)));   // 0x0056cf66
                break;
            case 6:
                sprintf(addressString, "AF_IPX %s:%s:%u", tmp2, tmp1, ((sockaddr_ipx*)af_data)->sa_socket);  // 0x005c5f6c; 0x0062670c
                break;
            case 0x45:
                sprintf(addressString, "AF_COMPORT %u", ((sockaddr_com*)af_data)->scom_port);  // 0x005c5f6c; 0x0062671c
                break;
            default:
                sprintf(addressString, "unknown address family (%u)", af);  // 0x005c5f6c; 0x0062672c
                break;
        }

        EnterCriticalSection(&rdp->conn_eventq.lock); // 0x005e3138
        pqueue_insert(&rdp->conn_eventq.q, &((connection_t*)conn)->cn_event_queue_link);   // 0x00561600
        connhash_insert(&rdp->addr_map, (connection_t*)(conn));   // 0x00561bc0
        LeaveCriticalSection(&rdp->conn_eventq.lock); // 0x005e313c
        connhash_lock(&((connection_t*)conn)->cn_rdp->addr_map, af_data);   // 0x00561ab0
        *outConnectionPtr = (connection_t*)conn;
        return rv;
    }
    result = *(volatile int*)&connectionFlags;

cleanup:
    if (conn != 0) {
        connection_destroy((connection_t*)(conn));   // 0x0055e180
        free(conn);  // 0x005c7bed
    }
    return result;
}
#pragma optimize("", on)


