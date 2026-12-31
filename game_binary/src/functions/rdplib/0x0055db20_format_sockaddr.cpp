// 0x0055db20 format_sockaddr
// Source shape: `int familyType` with an explicit cast (the XOR+MOV form).

#include <stdio.h>  // sprintf (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
#pragma optimize("t", on)

extern "C" unsigned short __stdcall ntohs(unsigned short netshort);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub)
extern "C" char* __stdcall inet_ntoa(int in_addr_value);   // 0x0056cf6c _inet_ntoa@4 (library_names.h:141; WSOCK32 linker stub; this file's types kept)


// 0x0055db20
void __cdecl format_sockaddr(char* outputBuffer, short* addressFamily)   // the address stays short*: rdp-main2's sockaddr* needs a type in rdplib.h, and that alone builds 0 of 4
{
    char nodebuf[16];
    char netbuf[16];
    int familyType = (int)(unsigned short)((sockaddr_ipx*)addressFamily)->sa_family;   // every address starts with its family
    switch (familyType) {
    case 2:   // label: IPv4, read as a sockaddr_in (port at +2, address at +4); rdplib.h has no sockaddr_in (no <winsock.h>)
        sprintf(outputBuffer, "AF_INET %s:%u",  // 0x005c5f6c; 0x006266fc
                     inet_ntoa(*(int*)(addressFamily + 2)),   // 0x0056cf6c
                     ntohs(*(unsigned short*)(addressFamily + 1)));   // 0x0056cf66
        return;
    case 6:
        sprintf(outputBuffer, "AF_IPX %s:%s:%u",  // 0x005c5f6c; 0x0062670c
                     nodebuf, netbuf,
                     ((sockaddr_ipx*)addressFamily)->sa_socket);
        return;
    case 0x45:
        sprintf(outputBuffer, "AF_COMPORT %u", (int)((sockaddr_com*)addressFamily)->scom_port);  // 0x005c5f6c; 0x0062671c
        return;
    default:
        sprintf(outputBuffer, "unknown address family (%u)", familyType);  // 0x005c5f6c; 0x0062672c
        return;
    }
}
