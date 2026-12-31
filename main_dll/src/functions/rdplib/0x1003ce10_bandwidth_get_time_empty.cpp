#include "rdplib.h"

// 0x1003ce10 bandwidth_get_time_empty (the Mac client's name) -- when the line will have carried everything
unsigned int __cdecl bandwidth_get_time_empty(bandwidth_t* bandwidth)
{
    unsigned int scaled_bytes = bandwidth->queue_size;
    scaled_bytes *= 5;
    scaled_bytes *= 5;
    scaled_bytes *= 5;
    scaled_bytes <<= 3;
    return scaled_bytes / bandwidth->bandwidth + bandwidth->queue_time;
}
