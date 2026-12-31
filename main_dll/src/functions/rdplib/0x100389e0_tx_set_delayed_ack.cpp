#include "rdplib.h"

// 0x100389e0 tx_set_delayed_ack (the Mac client's name) -- an ack is due, in 50 ms at the latest; a packet that goes out before that takes it along
void __cdecl tx_set_delayed_ack(connection_t* conn)
{
    int already_due = conn->tx_delayed_ack;
    if (!already_due) {
        conn->tx_delayed_ack = 1;
        conn->tx_ack_time = time_get_ms() + 0x32;   // 50 ms
    }
}
