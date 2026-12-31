#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x00564420 bandwidth_init
// 0x00564420
void __cdecl bandwidth_init(bandwidth_t* timerPtr) {
    bandwidth_t* b = timerPtr;
    *(volatile int*)timerPtr = 0;   // queue_size, a pinned store as the original's
    b->queue_time = ((int)time_get_ms() /* 0x00562fe0 */);
    b->bandwidth = 0xBB8;
}
