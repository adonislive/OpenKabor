#include "rdplib.h"

// 0x100370c0 rdp_serial_get_time_empty (the Mac client's name) -- serial_get_time_empty for the domain's serial line
unsigned int __cdecl rdp_serial_get_time_empty(rdp_t* rdp)
{
    return serial_get_time_empty(&rdp->serial);
}
