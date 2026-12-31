#include "Comms.h"

// 0x1002cb70 -- the next message, or 0 when none came within timeout milliseconds or the network is closed. The caller frees it with fast_free
msg_arrival_t * __cdecl receiveMessage(rdp_t *rdp, unsigned int timeout)
{
    if (!sisa_rdp_alive)   // 0x1028ccb8
        return 0;
    return rdp_receive(rdp, timeout);
}
