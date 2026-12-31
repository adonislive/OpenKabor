// 0x0055ec60 connection_linger_expired
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("agt", on)
// 0x0055ec60
unsigned int __cdecl connection_linger_expired(connection_t* c) {   // Mac's and rdp-main2's types; its one caller, ServiceConnection in rdp_io_thread 0x0055cb80, casts its int conn, and that file drops a same-type cast in DrainPending to keep its cast count, since its scope table is placed by its $T name
    int time = time_get_ms();   // 0x00562fe0
    int diff = c->cn_delete_time - time;
    int flag = c->cn_closed;
    if (flag && diff <= 10)
        return 1;
    return 0;
}
#pragma optimize("s", on)
