// 0x005630d0 serial_init
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
// list_init 0x00561d50 (rdplib.h)
// serial_rx_init 0x005648c0 (rdplib.h)
#pragma optimize("t", on)
// 0x005630d0
void __cdecl serial_init(serial_t* s) {
    tx_bufq_t* sub = &s->tx_in_progress;
    s->file = (void*)-1;   // no port: nothing in the game opens one
    s->rx_state = 0;
    list_init((list_t*)sub);   // 0x00561d50
    sub->bytes = 0;
    serial_rx_init(&s->serial_rx);   // 0x005648c0
    memset(&s->stats, 0, sizeof(serial_stat_t));
}
#pragma optimize("s", on)
