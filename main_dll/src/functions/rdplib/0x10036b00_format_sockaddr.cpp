#include <stdio.h>
#include "rdplib.h"

// 0x10036b00 format_sockaddr (the Mac client's name) -- writes an address as text, for the log. Mistake of the DLL: for IPX it prints two buffers that
// nothing fills
void __cdecl format_sockaddr(char* output, sockaddr* address)
{
    char nodebuf[16];
    char netbuf[16];
    int familyType = address->sa_family;
    switch (familyType) {
    case AF_INET:
        sprintf(output, "AF_INET %s:%u",
                     inet_ntoa(((sockaddr_in*)address)->sin_addr),
                     ntohs(((sockaddr_in*)address)->sin_port));
        return;
    case AF_IPX:
        sprintf(output, "AF_IPX %s:%s:%u",
                     nodebuf, netbuf,
                     ((sockaddr_ipx*)address)->sa_socket);
        return;
    case AF_COMPORT:   // a serial line
        sprintf(output, "AF_COMPORT %u", ((sockaddr_com*)address)->scom_port);
        return;
    default:
        sprintf(output, "unknown address family (%u)", familyType);
        return;
    }
}
