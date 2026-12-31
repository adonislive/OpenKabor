#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005618f0 connhash_init
void __cdecl connhash_init(connhash_t* counterPtr) {
    connhash_t* connHash = counterPtr;
    connHash->table_size = 0;
    connHash->table = 0;
}
