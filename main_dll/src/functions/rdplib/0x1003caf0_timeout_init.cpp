#include "rdplib.h"

// 0x1003caf0 timeout_init (the Mac client's name) -- starts the average with one round-trip time, which the first sample will replace. The last
// parameter isn't used
void __cdecl timeout_init(timeout_t* timeout, unsigned int rtt, unsigned short)
{
    memset(timeout, 0, sizeof(timeout_t));
    if (rtt >= 0xFFFF) rtt = 0xFFFF;
    timeout->sample[0].weight = 1;
    timeout->sum_weight = 1;
    timeout->sample[0].time_rt = (unsigned short)rtt;
    unsigned int short_rtt = rtt & 0xFFFF;
    timeout->sum_weighted_times = short_rtt;
    unsigned int squared = short_rtt * short_rtt;
    timeout->sum_weighted_squares = squared;
    timeout->std_deviation = 0;
    timeout->weighted_avg = (unsigned short)rtt;
}
