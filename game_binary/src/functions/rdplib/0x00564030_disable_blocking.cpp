#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" int __stdcall ioctlsocket(unsigned int s, long cmd, unsigned long* argp);

#pragma optimize("t", on)
// 0x00564030
unsigned int disable_blocking(int socket_handle)
{
    unsigned long non_blocking_flag = 1;
    int result = ioctlsocket(socket_handle, 0x8004667e, &non_blocking_flag);
    return result != 0;
}
