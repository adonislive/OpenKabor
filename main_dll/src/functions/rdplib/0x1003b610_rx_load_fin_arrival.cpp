#include "rdplib.h"

// 0x1003b610 rx_load_fin_arrival (the Mac client's name) -- returns the last message, which rx_save_fin_arrival kept, or 0, and doesn't keep it any
// longer
msg_arrival_t* __cdecl rx_load_fin_arrival(connection_t* c)
{
    msg_arrival_t* pending = c->rx_fin_storage;
    c->rx_fin_storage = 0;
    return pending;
}
