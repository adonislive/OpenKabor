#include "rdplib.h"

// 0x1003cd10 bandwidth_enqueue_bytes (the Mac client's name) -- counts bytes that are sent now, after taking off what the line has carried since the
// last time
void __cdecl bandwidth_enqueue_bytes(bandwidth_t* bandwidth, unsigned int bytesToAdd)
{
    if (bandwidth->queue_size > 0) {
        unsigned int currentTime = time_get_ms();
        unsigned int elapsed;
        unsigned int bytesPerSecond;
        unsigned int queued;
        unsigned __int64 carried;
        elapsed = currentTime - bandwidth->queue_time;
        bytesPerSecond = bandwidth->bandwidth;
        carried = (unsigned __int64)bytesPerSecond * elapsed;
        queued = bandwidth->queue_size;
        if (carried / 1000 >= queued) {
            bandwidth->queue_size = 0;
        } else {
            bandwidth->queue_size = queued - (bytesPerSecond * elapsed) / 1000;
        }
        bandwidth->queue_time = currentTime;
    }
    bandwidth->queue_size += bytesToAdd;
    bandwidth->queue_time = time_get_ms();
}
