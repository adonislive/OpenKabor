#include <stdlib.h>
#include "rdplib.h"

// 0x1003a760 connhash_destroy (the Mac client's name) -- frees the table, not the connections
void __cdecl connhash_destroy(connhash_t* hashTable)
{
    if (hashTable->table != 0) {
        for (unsigned int i = 0; i < hashTable->table_size; i++) {
            list_destroy(&hashTable->table[i].list);
            DeleteCriticalSection(&hashTable->table[i].lock);
        }
        free(hashTable->table);
        hashTable->table = 0;
    }
}
