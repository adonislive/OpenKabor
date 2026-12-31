#include "rdplib.h"

// 0x1003cd90 bandwidth_get_queue_size (the Mac client's name) -- how many of the bytes sent the line can't have carried yet
unsigned int __cdecl bandwidth_get_queue_size(bandwidth_t* bandwidth)
{
    if (bandwidth->queue_size > 0) {
        unsigned int current_time = time_get_ms();
        unsigned int last_update = bandwidth->queue_time;
        unsigned int elapsed = current_time - last_update;
        unsigned __int64 carried = (unsigned __int64)bandwidth->bandwidth * elapsed;
        unsigned int queued = bandwidth->queue_size;
        if (carried / 1000 >= queued) {
            bandwidth->queue_size = 0;
        } else {
            bandwidth->queue_size = queued - (bandwidth->bandwidth * elapsed) / 1000;
        }
        bandwidth->queue_time = current_time;
    }
    return bandwidth->queue_size;
}
