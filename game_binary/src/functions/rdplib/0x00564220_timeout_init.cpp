// COMPILE_FLAGS: /Og /Oy
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" void* memset(void*, int, unsigned int);
#pragma intrinsic(memset)
#pragma optimize("t", on)

// 0x00564220
void __cdecl timeout_init(timeout_t* s, unsigned int maxPacketRate, unsigned short)   // third argument per the callers and the Mac symbol timeout_init (_timeout_t*, unsigned, unsigned short), unused here
{
    timeout_t* t = s;
    memset(t, 0, sizeof(timeout_t));

    if (maxPacketRate >= 0xFFFF) maxPacketRate = 0xFFFF;

    t->sample[0].weight = 1;
    t->sum_weight = 1;
    t->sample[0].time_rt = (unsigned short)maxPacketRate;
    unsigned int rd = maxPacketRate & 0xFFFF;
    t->sum_weighted_times = rd;
    unsigned int sq = rd * rd;
    t->sum_weighted_squares = sq;
    t->std_deviation = 0;
    t->weighted_avg = (unsigned short)maxPacketRate;
}

// Source shape: maxPacketRate's last use, the weighted_avg store, comes at the end of the body. That keeps its register (ECX)
// live across the multiply and the zero stores, so the rd * rd product takes callee-saved ESI (the original's PUSH ESI /
// MOV ESI,EAX / IMUL ESI,EAX) and the zero reuses rd's EAX (XOR EAX,EAX); the scheduler then moves the weighted_avg store
// back to its early slot.
