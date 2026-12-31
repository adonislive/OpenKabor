
// 0x00561bc0 connhash_insert
// Source shape: /Ot (LEA chains for the multiply, ADD ESP for the cleanup).

// connhash_hash 0x00561b30 (rdplib.h)
// list_insert 0x00561e50 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);  // 0x005e3138 EnterCriticalSection IAT
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);  // 0x005e313c LeaveCriticalSection IAT

#pragma optimize("t", on)
// 0x00561bc0
void __cdecl connhash_insert(connhash_t* hashTable, connection_t* connectionPtr) {
    connhash_t* connHash = hashTable;
    connection_t* c = connectionPtr;
    int hashIndex = ((int)connhash_hash(hashTable, (char*)&c->tx_remote_addr));   // 0x00561b30
    int bin = hashIndex & 0xFFFF;
    EnterCriticalSection(&connHash->table[bin].lock); // 0x005e3138
    c->cn_ref_count = 1;
    list_insert(&connHash->table[bin].list, &c->cn_addr_map_link);
    LeaveCriticalSection(&connHash->table[bin].lock); // 0x005e313c
}
#pragma optimize("", on)
