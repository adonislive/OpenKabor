// 0x00561990 connhash_create
#include <stdlib.h>  // malloc (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)

// list_init 0x00561d50 (rdplib.h)
// list_create 0x00561d70 (rdplib.h)
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*); // 0x005e31f8 InitializeCriticalSection import slot

typedef void (__stdcall *InitCSFn)(void*);

#pragma optimize("t", on)
// 0x00561990
unsigned int __cdecl connhash_create(connhash_t* hashTable, unsigned short bucketSizeExponent)
{
    connhash_t* connHash = hashTable;
    unsigned int bucketCount = 1 << (bucketSizeExponent - 1);
    connHash->table_size = (unsigned short)bucketCount;
    void* bucketMemory = malloc((bucketCount & 0xffff) * sizeof(hashbin_t));  // 0x005c8414
    connHash->table = (hashbin_t*)bucketMemory;
    memset(bucketMemory, 0, (unsigned int)connHash->table_size * sizeof(hashbin_t));
    if (connHash->table != 0) {
        unsigned int i = 0;
        if (i < connHash->table_size) {
            InitCSFn pICS = InitializeCriticalSection; // 0x005e31f8
            do {
                list_init(&connHash->table[i].list);   // 0x00561d50
                list_create(&connHash->table[i].list, 1, (keycmp_f)sockaddr_cmp);   // 0x00561d70; 0x00561910 sockaddr_cmp, by symbol
                pICS(&connHash->table[i].lock);
                i++;
            } while (i < connHash->table_size);
        }
    }
    return connHash->table == 0;
}
#pragma optimize("", on)
