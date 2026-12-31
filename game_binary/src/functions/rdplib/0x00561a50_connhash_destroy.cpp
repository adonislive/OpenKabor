
// 0x00561a50 connhash_destroy: destroys each bin's list and lock, then frees the table

#include <stdlib.h>  // free (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
void __cdecl list_destroy(int);   // definer's C++ declaration; 0x005aac00
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*); // 0x005e3104 DeleteCriticalSection

#pragma optimize("t", on)
// 0x00561a50
void __cdecl connhash_destroy(connhash_t* connHash)
{
    hashbin_t* data = connHash->table;
    if (data != 0) {
        unsigned int i = 0;
        if (connHash->table_size > 0) {
            void (__stdcall* freeFn)(void*) = DeleteCriticalSection; // 0x005e3104
            do {
                list_destroy((int)&connHash->table[i].list);   // list_destroy (0x005aac00: an empty function, one copy with CXMLDataManager::IndexAll)
                freeFn(&connHash->table[i].lock);
                i++;
            } while (i < (unsigned short)connHash->table_size);
        }
        free(connHash->table);  // 0x005c7bed
        connHash->table = 0;
    }
}
#pragma optimize("", on)
