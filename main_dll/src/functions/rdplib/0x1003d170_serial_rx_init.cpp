#include "rdplib.h"

// 0x1003d170 serial_rx_init (the Mac client's name) -- sets up an empty ring without memory
void __cdecl serial_rx_init(serial_rx_t* serial_rx)
{
    memset(serial_rx, 0, sizeof(serial_rx_t));
}
