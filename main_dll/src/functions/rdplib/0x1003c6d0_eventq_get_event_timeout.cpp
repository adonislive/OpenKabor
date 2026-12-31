#include "rdplib.h"

// 0x1003c6d0 eventq_get_event_timeout (the Mac client's name) -- how long it is until the first connection is due, for select: timeout, or 0 when
// none is due at any time
timeval* __cdecl eventq_get_event_timeout(eventq_t* eventq, timeval* timeout)
{
    connection_t* connection = (connection_t*)pqueue_peek_head(&eventq->q);
    if (connection != 0 && connection->cn_event_time.infinite == 0) {
        unsigned long current_time = time_get_ms();
        int time_remaining = connection->cn_event_time.time - current_time;
        if (time_remaining < 0) {
            timeout->tv_sec = 0;
            timeout->tv_usec = 0;
            return timeout;
        }
        timeout->tv_sec = (unsigned int)time_remaining / 1000;
        timeout->tv_usec = ((unsigned int)time_remaining % 1000) * 1000;
        return timeout;
    }
    return 0;
}
