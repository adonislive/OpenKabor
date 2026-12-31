
// 0x0055e0d0 rdp_get_serial_stall_time
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// serial_get_stall_time 0x00563a90 (rdplib.h)

// 0x0055e0d0
unsigned int __cdecl rdp_get_serial_stall_time(rdp_t* rdp)
{
    return serial_get_stall_time(&rdp->serial);   // 0x00563a90
}
