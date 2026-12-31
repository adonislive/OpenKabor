#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpManager.h"
// 0x00551b06 UdpManager::EstablishConnection (Mac, 2003; our earlier name NetworkManager_CreateNetworkConnection)
// member function, ECX=this (kept in ESI), RET 12, SEH (__EH_prolog cookie=0x5db61a)
// 0x00552212 is the UdpConnection constructor (not a separate initialize)

// label: Winsock's hostent, declared here because the build declares its Win32 / Winsock calls itself (library_names.h) and
// includes no <windows.h>; <winsock.h> brings <windows.h> in (measured on ActualSendHelper: the same code, plus a
// uuid.lib defaultlib in the object).
struct hostent_n {   // Winsock's hostent
    char* h_name;
    char** h_aliases;
    short h_addrtype;
    short h_length;
    char** h_addr_list;
};

extern "C" {
    unsigned int __stdcall inet_addr(const char*);   // 0x0056cf78 _inet_addr@4 (library_names.h:143; WSOCK32 linker stub; this file's types kept)
    void* __stdcall gethostbyname(const char*);   // 0x0056cfb4 _gethostbyname@4 (library_names.h:153; WSOCK32 linker stub)
}

#include "UdpIpAddress.h"   // UdpLibrary::UdpIpAddress, ctor 0x005511e1
// 0x00551b06
UdpLibrary::UdpConnection* UdpLibrary::UdpManager::EstablishConnection(const char* addr, int port, int flag)
{
    if (mConnectionListCount < mParams.maxConnections) {
        unsigned int v = inet_addr(addr);   // 0x0056cf78
        if (v == 0xFFFFFFFF) {
            hostent_n* h = (hostent_n*)gethostbyname(addr);   // 0x0056cfb4
            if (!h) return 0;
            v = *(unsigned int*)*h->h_addr_list;
        }
        UdpIpAddress ip(v);   // 0x005511e1
        if (AddressGetConnection(ip, port) == 0) { // 0x0055209d
            return new UdpLibrary::UdpConnection(this, ip, port, flag);   // 0x00552212
        }
    }
    return 0;
}
