#include <math.h>
#include "rdplib.h"

// 0x1003cb60 timeout_add_sample (the Mac client's name) -- adds a round-trip time to the average and drops the oldest of the 64. Its weight is 0x3ff
// divided by weight_div, how often the message was sent; the DLL only passes 1. Mistake of the DLL: two products are cut to 32 bits. With 64 samples the
// deviation is 256 ms or more as soon as the average is above about 256 ms, and a time of 2050 ms or more also makes it wrong
void __cdecl timeout_add_sample(timeout_t* timeout, unsigned int rtt, unsigned short weight_div)
{
    int idx = timeout->oldest_sample;
    rt_sample_t* oldest = &timeout->sample[idx];
    unsigned short* oldest_weight = &oldest->weight;
    unsigned int old_prod = *oldest_weight * oldest->time_rt;
    timeout->sum_weighted_times -= old_prod;
    timeout->sum_weighted_squares -= oldest->time_rt * old_prod;
    timeout->sum_weight -= *oldest_weight;
    if (rtt >= 0xffff) rtt = 0xffff;
    oldest->time_rt = (unsigned short)rtt;
    int new_weight = 0x3ff / (weight_div & 0xffff);
    if (new_weight < 1) new_weight = 1;
    timeout->sample[timeout->oldest_sample].weight = (unsigned short)new_weight;
    idx = timeout->oldest_sample;
    rt_sample_t* newest = &timeout->sample[idx];
    unsigned int new_prod = newest->weight * newest->time_rt;
    timeout->sum_weighted_times += new_prod;
    timeout->sum_weighted_squares += newest->time_rt * new_prod;
    timeout->sum_weight += newest->weight;
    unsigned int new_sum = timeout->sum_weighted_times;
    unsigned short mean = (unsigned short)(new_sum / timeout->sum_weight);
    timeout->weighted_avg = mean;
    if (timeout->sum_weight > 1) {
        __int64 numer = timeout->sum_weighted_squares - (mean * new_sum);
        double deviation = (double)numer / (timeout->sum_weight - 1);
        deviation = sqrt(deviation);
        timeout->std_deviation = (unsigned short)deviation;
        timeout->oldest_sample = (idx + 1) & 0x3f;
        return;
    }
    timeout->std_deviation = 0;
    timeout->oldest_sample = (idx + 1) & 0x3f;
}
