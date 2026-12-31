
// 0x0055ea50 connection_event_process
// tx_tx 0x00560730 (rdplib.h)
// tx_send_alive 0x0055fc20 (rdplib.h)
// trace_send 0x0055fcd0 (rdplib.h)
// connection_recalc_event_timeout 0x0055e1a0 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("gty", on)
// 0x0055ea50
void __cdecl connection_event_process(connection_t* c, unsigned int curTime, timeout_data* t) {
    for (;;) {
        switch (c->cn_event_type) {
        case 1: return;
        case 2: tx_tx(c); break;   // 0x00560730
        case 3: tx_send_alive(c); break;   // 0x0055fc20
        case 4: trace_send(c); break;   // 0x0055fcd0
        }
        connection_recalc_event_timeout(c, t);   // 0x0055e1a0
        if (t->infinite != 0) return;
        if ((int)(curTime - t->time) < 0) return;
    }
}
#pragma optimize("s", on)
