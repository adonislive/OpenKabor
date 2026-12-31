#include "rdplib.h"

// 0x10039f70 msg_arrival_get_sender (the Mac client's name) -- the connection that a message came from, or 0
connection_t* __cdecl msg_arrival_get_sender(const msg_arrival_t* msg)
{
    return msg->sender;
}
