#include <stdlib.h>
#include "rdplib.h"

// 0x1003a6b0 connhash_create (the Mac client's name) -- makes the table's bins: 1, 2, 4 and so on for a bucketSizeExponent of 1, 2, 3. Returns 0, or 1
// without memory. Mistake of the DLL: it clears the memory before it tests whether there is any
unsigned int __cdecl connhash_create(connhash_t* hashTable, unsigned short bucketSizeExponent)
{
    unsigned int bucketCount = 1 << (bucketSizeExponent - 1);
    hashTable->table_size = (unsigned short)bucketCount;
    hashbin_t* bucketMemory = (hashbin_t*)malloc((bucketCount & 0xffff) * sizeof(hashbin_t));
    hashTable->table = bucketMemory;
    memset(bucketMemory, 0, hashTable->table_size * sizeof(hashbin_t));
    if (hashTable->table != 0) {
        for (unsigned int i = 0; i < hashTable->table_size; i++) {
            list_init(&hashTable->table[i].list, 0x10, 0x478, sockaddr_cmp);   // connection_t's link at 0x10, its tx_remote_addr at 0x478
            InitializeCriticalSection(&hashTable->table[i].lock);
        }
    }
    return hashTable->table == 0;
}
