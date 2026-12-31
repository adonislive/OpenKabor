// 0x00563c10 ascending_timeout_data_cmp
// Source shape: diff is reused for the inner subtraction, so it writes the outer result's register (EAX), not a fresh local
// in ECX.

#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)

// 0x00563c10
int __cdecl ascending_timeout_data_cmp(void* arg1, void* arg2)   // eventq_create's (0x00563be0) key order (two timeout_data): finite times first, earliest first
{
    int diff = ((timeout_data*)arg1)->infinite - ((timeout_data*)arg2)->infinite;
    if (diff == 0 && ((timeout_data*)arg1)->infinite == 0) {
        diff = ((timeout_data*)arg1)->time - ((timeout_data*)arg2)->time;
        if (diff > 0) return 1;
        if (diff < 0) diff = -1;
    }
    return diff;
}
