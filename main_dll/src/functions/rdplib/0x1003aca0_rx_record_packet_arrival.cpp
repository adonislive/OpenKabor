#include "rdplib.h"

// 0x1003aca0 rx_record_packet_arrival (the Mac client's name) -- notes that a packet has just come
void __cdecl rx_record_packet_arrival(connection_t* c)
{
    c->rx_time_last_arrival = time_get_ms();
}
