#include "rdplib.h"

// connhash_hash (its name in eqgame.exe's source): the bin that an address belongs to. Only AF_INET addresses are spread over the bins.
// The DLL has it expanded in the three functions that use it, with no copy of its own. By sockaddr_in's field names it gives other bytes.
static __inline unsigned short connhash_hash(connhash_t* hashTable, char* addressData)
{
    switch (*(unsigned short*)addressData) {
    case AF_INET: {
        unsigned int ip = *(unsigned int*)(addressData + 4);   // sin_addr
        unsigned short hash = (unsigned short)((ip >> 24) ^ (ip >> 12));
        hash ^= *(unsigned short*)(addressData + 2);   // sin_port
        hash ^= *(unsigned short*)(addressData + 4);
        return hash & (hashTable->table_size - 1);
    }
    default:
        return 0;
    }
}

// 0x1003a7c0 connhash_lock (the Mac client's name) -- finds the connection to an address, takes a reference to it and locks it; rdp_unlock undoes both.
// Returns 0 when there is none
connection_t* __cdecl connhash_lock(connhash_t* hashTable, void* key)
{
    unsigned short bin = connhash_hash(hashTable, (char*)key);
    EnterCriticalSection(&hashTable->table[bin].lock);
    connection_t* connection = (connection_t*)list_find_link_by_key(&hashTable->table[bin].list, key);
    if (connection != 0) {
        ++connection->cn_ref_count;
    }
    LeaveCriticalSection(&hashTable->table[bin].lock);
    if (connection != 0) {
        EnterCriticalSection(&connection->cn_lock);
    }
    return connection;
}
