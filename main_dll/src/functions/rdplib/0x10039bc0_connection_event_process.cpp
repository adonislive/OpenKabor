#include "rdplib.h"

// 0x10039bc0 connection_event_process (the Mac client's name) -- does everything that is due at curTime and puts the next time into due.
// CONNECTION_EVENT_DELETE is left to the caller
void __cdecl connection_event_process(connection_t* c, unsigned int curTime, timeout_data* due)
{
    do {
        switch (c->cn_event_type) {
        case CONNECTION_EVENT_DELETE: return;
        case CONNECTION_EVENT_TX: tx_tx(c); break;
        case CONNECTION_EVENT_ALIVE: tx_send_alive(c); break;
        case CONNECTION_EVENT_TRACE: trace_send(c); break;
        }
        connection_recalc_event_timeout(c, due);
    } while (due->infinite == 0 && (int)(curTime - due->time) >= 0);
}
