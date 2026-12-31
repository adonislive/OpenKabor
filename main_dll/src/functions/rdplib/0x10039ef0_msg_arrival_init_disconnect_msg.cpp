#include "rdplib.h"

// 0x10039ef0 msg_arrival_init_disconnect_msg (the Mac client's name) -- makes an empty message that tells the program that connection c is gone
void __cdecl msg_arrival_init_disconnect_msg(msg_arrival_t* msg, connection_t* c)
{
    memset(msg, 0, sizeof(msg_arrival_t));
    msg->sender = c;
}
