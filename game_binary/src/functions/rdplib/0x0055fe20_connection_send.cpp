// COMPILE_FLAGS: /Og /Oy
// connection_sendv 0x0055fe60 (rdplib.h)

#include "rdplib.h"   // rdplib declarations (real names, one header)
// 0x0055fe20 connection_send
unsigned int __cdecl connection_send(connection_t* conn, const char* data, unsigned int len, unsigned int flags, unsigned int reliable)   // returns connection_sendv's (0x0055fe60) result, which callers use
{
    iov_t iov;
    iov.data = (void*)data;
    iov.size = len;
    return connection_sendv(conn, &iov, (unsigned int)(int)(1), flags, reliable);   // 0x0055fe60
}
