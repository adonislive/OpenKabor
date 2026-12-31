
// 0x00562130 rx_create

// list_create 0x00561d70 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00562130
unsigned int __cdecl rx_create(connection_t* c) {
    list_create((list_t*)&c->rx_reassembly_pool, 1, uint16_cmp);   // 0x00561d70; 0x00564870 uint16_cmp, by symbol
    sequencer_t* p = c->rx_sequencer;
    int i = 20;
    do {
        list_create((list_t*)(p), 1, uint8_cmp);   // 0x00561d70; 0x005648a0 uint8_cmp, by symbol
        p++;
    } while (--i);
    return 0;
}
#pragma optimize("s", on)
