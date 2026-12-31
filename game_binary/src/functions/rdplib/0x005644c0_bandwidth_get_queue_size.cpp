#include "rdplib.h"   // rdplib declarations (real names, one header)

#pragma optimize("t", on)
// 0x005644c0
unsigned int __cdecl bandwidth_get_queue_size(bandwidth_t* bucket)
{
    bandwidth_t* b = bucket;
    if (b->queue_size > 0) {
        unsigned int current_time = time_get_ms() /* 0x00562fe0 */;
        unsigned int last_update = b->queue_time;
        unsigned int elapsed = current_time - last_update;
        unsigned __int64 tokens_to_add = (unsigned __int64)b->bandwidth * elapsed;
        unsigned int tokens = b->queue_size;

        if (tokens_to_add / 1000 >= tokens) {
            b->queue_size = 0;
        } else {
            b->queue_size = tokens - (b->bandwidth * elapsed) / 1000;
        }
        b->queue_time = current_time;
    }
    return b->queue_size;
}
#pragma optimize("", on)
