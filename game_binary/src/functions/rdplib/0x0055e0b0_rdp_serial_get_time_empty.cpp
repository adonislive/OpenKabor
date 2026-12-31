
// 0x0055e0b0 rdp_serial_get_time_empty
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// serial_get_time_empty 0x00563a30 (rdplib.h)

// 0x0055e0b0
unsigned int __cdecl rdp_serial_get_time_empty(rdp_t* rdp)
{
    return serial_get_time_empty(&rdp->serial);   // 0x00563a30
}
