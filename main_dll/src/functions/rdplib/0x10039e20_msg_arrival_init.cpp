#include "rdplib.h"

// 0x10039e20 msg_arrival_init (the Mac client's name) -- sets up a message that is to come in, with no part yet and no sender
void __cdecl msg_arrival_init(msg_arrival_t* msg, unsigned short fragid)
{
    msg->fragments_collected = 0;
    msg->fragid = fragid;
    msg->sender = 0;
}
