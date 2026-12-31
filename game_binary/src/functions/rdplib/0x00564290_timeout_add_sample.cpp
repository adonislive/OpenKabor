// 0x00564290 timeout_add_sample
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

#pragma optimize("t", on)

// 0x00564290
void __cdecl timeout_add_sample(timeout_t* stats, unsigned int rtt, unsigned short weight_div)
{
    timeout_t* t = stats;
    int idx = t->oldest_sample;
    rt_sample_t* e = &t->sample[idx];
    unsigned short* w = &e->weight;

    // 1. Remove OLD entry contributions
    unsigned int old_prod = (unsigned int)*w * (unsigned int)e->time_rt;
    t->sum_weighted_times -= old_prod;
    t->sum_weighted_squares -= (unsigned int)((unsigned int)e->time_rt * old_prod);
    t->sum_weight -= *w;

    // 2. Clamp & store NEW rtt
    if (rtt >= 0xffff) rtt = 0xffff;
    e->time_rt = (unsigned short)rtt;

    // 3. Compute & store NEW weight
    int new_w = 0x3ff / (weight_div & 0xffff);
    if (new_w < 1) new_w = 1;
    t->sample[t->oldest_sample].weight = (unsigned short)new_w;

    // 4. Add NEW contributions (reload idx - original asm explicitly does this)
    idx = t->oldest_sample;
    rt_sample_t* s = &t->sample[idx];
    unsigned int new_prod = (unsigned int)s->weight * (unsigned int)s->time_rt;
    t->sum_weighted_times += new_prod;
    t->sum_weighted_squares += (unsigned int)((unsigned int)s->time_rt * new_prod);
    t->sum_weight += (unsigned short)s->weight;

    // 5. Compute mean
    unsigned int new_sum = t->sum_weighted_times;
    unsigned short mean = (unsigned short)(new_sum / t->sum_weight);
    t->weighted_avg = mean;

    // 6. Compute std-dev if enough samples
    if (t->sum_weight > 1) {
        __int64 numer = t->sum_weighted_squares - (unsigned int)((unsigned int)mean * new_sum);
        double v = (double)numer / (int)(t->sum_weight - 1);
        v = sqrt(v);
        t->std_deviation = (unsigned short)(int)v;
        t->oldest_sample = (idx + 1) & 0x3f;
        return;
    }
    t->std_deviation = 0;
    t->oldest_sample = (idx + 1) & 0x3f;
}
