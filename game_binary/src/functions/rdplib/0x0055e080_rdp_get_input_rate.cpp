#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x0055e080 rdp_get_input_rate
unsigned int __cdecl rdp_get_input_rate(rdp_t* rdp) {
    return rdp->bytes_per_second;
}
