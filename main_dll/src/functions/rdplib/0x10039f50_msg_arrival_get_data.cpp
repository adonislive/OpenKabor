#include "rdplib.h"

// 0x10039f50 msg_arrival_get_data (the Mac client's name) -- a message's data, or 0 when it is empty
char* __cdecl msg_arrival_get_data(const msg_arrival_t* msg)
{
    int size = msg->size;
    if (size) {
        return (char*)(msg + 1);
    }
    return 0;
}
