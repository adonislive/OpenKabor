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

// 0x1003a850 connhash_insert (the Mac client's name) -- puts a connection into the table, with one reference
void __cdecl connhash_insert(connhash_t* hashTable, connection_t* conn)
{
    unsigned short bin = connhash_hash(hashTable, (char*)&conn->tx_remote_addr);
    EnterCriticalSection(&hashTable->table[bin].lock);
    conn->cn_ref_count = 1;
    list_insert(&hashTable->table[bin].list, conn);
    LeaveCriticalSection(&hashTable->table[bin].lock);
}
