#include "rdplib.h"

// 0x10039de0 connection_linger_expired (the Mac client's name) -- 1 when a closed connection has stayed for its time (10 ms early at most), otherwise
// 0
unsigned int __cdecl connection_linger_expired(connection_t* c)
{
    int diff = c->cn_delete_time - time_get_ms();   // before the flag test, as the DLL computes it
    if (c->cn_closed && diff <= 10)
        return 1;
    return 0;
}
