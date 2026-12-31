#include "rdplib.h"

// 0x1003b630 rx_save_fin_arrival (the Mac client's name) -- keeps the last message (FIN) until all before it have come
void __cdecl rx_save_fin_arrival(connection_t* c, msg_arrival_t* message)
{
    c->rx_fin_storage = message;
    c->rx_fin_recvd = 1;
    c->rx_fin_msgid = message->msgid;
}
