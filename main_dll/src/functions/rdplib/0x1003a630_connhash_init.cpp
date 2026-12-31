#include "rdplib.h"

// 0x1003a630 connhash_init (the Mac client's name) -- sets up a table without bins
void __cdecl connhash_init(connhash_t* hashTable)
{
    hashTable->table_size = 0;
    hashTable->table = 0;
}
