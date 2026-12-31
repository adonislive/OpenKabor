#include "rdplib.h"

// 0x100380f0 connection_send (the Mac client's name) -- connection_sendv for data in one piece
unsigned int __cdecl connection_send(connection_t* c, const char* data, unsigned int len, unsigned int stream, unsigned int reliable)
{
    iov_t iov;
    iov.data = (void*)data;
    iov.size = len;
    return connection_sendv(c, &iov, 1, stream, reliable);
}
