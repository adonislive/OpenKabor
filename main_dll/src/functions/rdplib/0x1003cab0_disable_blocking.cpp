#include "rdplib.h"

// 0x1003cab0 disable_blocking (the Mac client's name) -- lets a socket's calls return at once instead of waiting. Returns 0, or 1 when Winsock
// refuses
unsigned int __cdecl disable_blocking(int socket_handle)
{
    unsigned long non_blocking_flag = 1;
    return ioctlsocket(socket_handle, FIONBIO, &non_blocking_flag) != 0;
}
