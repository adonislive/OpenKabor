#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x00551f37 UdpManager::SendPortAlive (Mac, 2003; our earlier name configureSocketKeepAlive)
// Source shape: data[1] is stored before optval, in the original's order.

extern "C" int __stdcall setsockopt(int, int, int, char*, int);   // 0x0056cf90 _setsockopt@20 (library_names.h:147; WSOCK32 linker stub; this file's parameter types kept)

// 0x00551f37
void UdpLibrary::UdpManager::SendPortAlive(UdpIpAddress ip, int port)
{
    unsigned char data[2];
    data[0] = 0;
    data[1] = 0x1c;   // packet type 0x1C, port alive
    int optval = 5;

    setsockopt(mUdpSocket, 0, 7, (char*)&optval, 4);   // 0x0056cf90: IP_TTL 5 for this send
    ActualSendHelper(data, 2, ip, port);   // 0x00551ed8
    setsockopt(mUdpSocket, 0, 7, (char*)&mStartTtl, 4);   // 0x0056cf90: back to the socket's own TTL
}
