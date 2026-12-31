// COMPILE_FLAGS: /Og /Oy

#include "rdplib.h"   // rdplib declarations (real names, one header)
// label: Winsock's timeval (rdplib.h declares it for this signature), defined here because the build includes no <winsock.h>.
struct timeval {
    long tv_sec;
    long tv_usec;
};

// pqueue_peek_head 0x005618d0 (rdplib.h)

// 0x00563c50
timeval* __cdecl eventq_get_event_timeout(eventq_t* heap_id, timeval* timeout_value)
{
    int connection = (int)pqueue_peek_head(&heap_id->q);   // 0x005618d0
    if (connection != 0 && ((connection_t*)connection)->cn_event_time.infinite == 0) {
        unsigned long current_time = time_get_ms() /* 0x00562fe0 */;
        int time_remaining = ((connection_t*)connection)->cn_event_time.time - (int)current_time;
        if (time_remaining < 0) {
            timeout_value->tv_sec = 0;
            timeout_value->tv_usec = 0;
            return timeout_value;
        }
        timeout_value->tv_sec = (unsigned int)time_remaining / 1000;
        timeout_value->tv_usec = ((unsigned int)time_remaining % 1000) * 1000;
        return timeout_value;
    }
    return 0;
}
