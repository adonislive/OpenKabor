#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x005622d0
void __cdecl rx_record_packet_arrival(connection_t* c)
{
    c->rx_time_last_arrival = time_get_ms() /* 0x00562fe0 */;
}
