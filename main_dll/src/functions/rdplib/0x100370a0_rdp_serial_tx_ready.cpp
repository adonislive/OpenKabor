#include "rdplib.h"

// 0x100370a0 rdp_serial_tx_ready (the Mac client's name) -- serial_tx_ready for the domain's serial line
unsigned int __cdecl rdp_serial_tx_ready(rdp_t* rdp)
{
    return serial_tx_ready(&rdp->serial);
}
