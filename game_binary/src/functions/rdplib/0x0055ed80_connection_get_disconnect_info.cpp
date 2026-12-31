#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x0055ed80 connection_get_disconnect_info
// cdecl, 3 args (connection_t* c, disconnect_info_t* o, unsigned int reason)
// If reason == 0xC, copies fields from conn to outBuf
// 0x0055ed80
void __cdecl connection_get_disconnect_info(connection_t* c, disconnect_info_t* o, unsigned int reason)
{
    if (reason == 0xC) {
        o->disconnect_reason = c->tx_disconnect_reason;
        o->icmp_code = c->rx_icmp_code;
        o->icmp_type = c->rx_icmp_type;
        o->icmp_from = c->rx_icmp_from;
    }
}
