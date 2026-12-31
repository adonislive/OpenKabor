#include "rdplib.h"

// connhash_hash (its name in eqgame.exe's source): the bin that an address belongs to, as in connhash_lock (0x1003a7c0)
static __inline unsigned short connhash_hash(connhash_t* hashTable, char* addressData)
{
    switch (*(unsigned short*)addressData) {
    case AF_INET: {
        unsigned int ip = *(unsigned int*)(addressData + 4);
        unsigned short hash = (unsigned short)((ip >> 24) ^ (ip >> 12));
        hash ^= *(unsigned short*)(addressData + 2);
        hash ^= *(unsigned short*)(addressData + 4);
        return hash & (hashTable->table_size - 1);
    }
    default:
        return 0;
    }
}

// 0x1003a8e0 connhash_subref (the Mac client's name) -- takes a reference off a connection. With the last one the connection leaves the table and is
// returned, to be freed; otherwise it returns 0
connection_t* __cdecl connhash_subref(connhash_t* hashTable, connection_t* c)
{
    connection_t* removed = 0;
    unsigned short bin = connhash_hash(hashTable, (char*)&c->tx_remote_addr);
    EnterCriticalSection(&hashTable->table[bin].lock);
    if (--c->cn_ref_count == 0) {
        removed = (connection_t*)list_remove_by_link(&hashTable->table[bin].list, c);
    }
    LeaveCriticalSection(&hashTable->table[bin].lock);
    return removed;
}
