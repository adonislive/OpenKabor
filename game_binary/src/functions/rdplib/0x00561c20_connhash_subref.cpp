
// 0x00561c20 connhash_subref
// __cdecl, 2 params. Its pair: 0x00561bc0 connhash_insert (both connhash.c)
// pragma_t (LEA chains for multiply *0x2C, ADD ESP cleanup)

// connhash_hash 0x00561b30 (rdplib.h)
// list_find_link_by_key 0x00561f40 (rdplib.h)
// list_remove_by_link 0x00561f80 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);  // 0x005e3138 EnterCriticalSection IAT
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);  // 0x005e313c LeaveCriticalSection IAT

#pragma optimize("t", on)
// 0x00561c20
connection_t* __cdecl connhash_subref(connhash_t* connHash, connection_t* c) {
    int removedConnection = 0;
    char* key = (char*)&c->tx_remote_addr;
    int hashIndex = ((int)connhash_hash(connHash, key));   // 0x00561b30
    int bin = hashIndex & 0xFFFF;
    EnterCriticalSection(&connHash->table[bin].lock); // 0x005e3138
    int refCount = c->cn_ref_count - 1;
    c->cn_ref_count = refCount;
    if (refCount == 0) {
        void* listHead = &connHash->table[bin].list;
        void* node = ((void*)list_find_link_by_key((list_t*)(listHead), key));   // 0x00561f40
        if (node != 0) {
            removedConnection = (int)list_remove_by_link((list_t*)(listHead), (rdp_link_t*)(node));   // 0x00561f80
        } else {
            removedConnection = 0;
        }
    }
    LeaveCriticalSection(&connHash->table[bin].lock); // 0x005e313c
    return (connection_t*)removedConnection;
}
#pragma optimize("", on)
