
// 0x00564540 bandwidth_get_time_empty
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// 0x00564540
unsigned int __cdecl bandwidth_get_time_empty(bandwidth_t* timeInfo) {
    bandwidth_t* b = timeInfo;
    unsigned int t = b->queue_size;   // the queued bytes, times 1000, over the rate
    t *= 5;
    t *= 5;
    t *= 5;
    t <<= 3;
    return t / b->bandwidth + b->queue_time;
}
#pragma optimize("", on)
