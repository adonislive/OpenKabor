
// 0x0055e090 rdp_serial_tx_ready
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)
// serial_tx_ready 0x00563a00 (rdplib.h)

// 0x0055e090
unsigned int __cdecl rdp_serial_tx_ready(rdp_t* rdp)
{
    return serial_tx_ready(&rdp->serial);   // 0x00563a00
}
