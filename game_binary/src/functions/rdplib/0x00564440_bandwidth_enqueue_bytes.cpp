
// 0x00564440 bandwidth_enqueue_bytes
#include "rdplib.h"   // rdplib declarations (real names, one header)

#pragma optimize("t", on)
// 0x00564440
void __cdecl bandwidth_enqueue_bytes(bandwidth_t* bandwidthQuota, unsigned int bytesToAdd)
{
    bandwidth_t* b = bandwidthQuota;
    if (b->queue_size > 0) {
        unsigned int currentTime = time_get_ms() /* 0x00562fe0 */;
        unsigned int elapsed;
        unsigned int decayRate;
        unsigned int currentQuota;
        unsigned __int64 decayAmount;
        elapsed = currentTime - b->queue_time;
        decayRate = b->bandwidth;
        decayAmount = (unsigned __int64)decayRate * elapsed;
        currentQuota = b->queue_size;

        if (decayAmount / 1000 >= currentQuota) {
            b->queue_size = 0;
        } else {
            b->queue_size = currentQuota - (unsigned int)(decayRate * elapsed) / 1000;
        }
        b->queue_time = currentTime;
    }
    b->queue_size += bytesToAdd;
    b->queue_time = time_get_ms() /* 0x00562fe0 */;
}
#pragma optimize("", on)
