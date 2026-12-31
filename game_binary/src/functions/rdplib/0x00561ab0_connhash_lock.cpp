
// 0x00561ab0 connhash_lock
// Same source file (connhash.c) as connhash_insert 0x00561bc0 and connhash_subref 0x00561c20.
// Source shape: EnterCriticalSection (0x005e3138) is called twice, so its IAT pointer is held in EBP (CALL EBP), loaded
// after connhash_hash 0x00561b30; LeaveCriticalSection (0x005e313c), called once, is a direct memory CALL. /Ot.

// connhash_hash 0x00561b30 (rdplib.h)
// list_find_link_by_key 0x00561f40 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);  // 0x005e3138 EnterCriticalSection IAT
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);  // 0x005e313c LeaveCriticalSection IAT

#pragma optimize("t", on)
// 0x00561ab0
connection_t* __cdecl connhash_lock(connhash_t* hashTable, void* key) {   // the key stays void*: rdp-main2's sockaddr* needs a type in rdplib.h, and that alone builds 0 of 4
    connhash_t* connHash = hashTable;
    int hashIndex = ((int)connhash_hash(hashTable, (char*)(key)));   // 0x00561b30
    void (__stdcall* pEnter)(void*) = EnterCriticalSection; // 0x005e3138
    int bin = hashIndex & 0xFFFF;
    pEnter(&connHash->table[bin].lock);
    void* listHead = &connHash->table[bin].list;
    rdp_link_t* node = list_find_link_by_key((list_t*)(listHead), key);   // 0x00561f40
    connection_t* connection;
    if (node != 0) {
        connection = (connection_t*)node->item;
    } else {
        connection = 0;
    }
    if (connection != 0) {
        ++connection->cn_ref_count;
    }
    LeaveCriticalSection(&connHash->table[bin].lock); // 0x005e313c
    if (connection != 0) {
        pEnter(&connection->cn_lock);
    }
    return connection;
}
#pragma optimize("", on)
