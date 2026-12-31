#include "rdplib.h"

// 0x1003ccf0 bandwidth_init (the Mac client's name) -- sets up a line on which nothing has been sent, for 3000 bytes a second
void __cdecl bandwidth_init(bandwidth_t* bandwidth)
{
    bandwidth->queue_size = 0;
    bandwidth->queue_time = time_get_ms();
    bandwidth->bandwidth = 0xBB8;   // 3000
}
