#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x00551ed8 UdpManager::ActualSendHelper (Mac, 2003; our earlier name sendUdpPacket)
#include <stdlib.h>  // rand (the real C runtime header)
extern "C" short __stdcall htons(int);   // 0x0056cf84 _htons@4 (library_names.h:145; WSOCK32 linker stub; this file's types kept)
extern "C" int __stdcall sendto(int, const void*, int, int, void*, int);   // 0x0056cfcc _sendto@24 (library_names.h:157; WSOCK32 linker stub; this file's types kept)

// label: Winsock's sockaddr_in, declared here because the build declares its Win32 / Winsock calls itself (library_names.h) and
// includes no <windows.h>; <winsock.h> brings <windows.h> in (measured on ActualSendHelper: the same code, plus a
// uuid.lib defaultlib in the object).
#pragma pack(push, 2)
struct SockAddr { short family; short port; int addr; char pad[8]; };
#pragma pack(pop)

#pragma optimize("y", off)
// 0x00551ed8
void UdpLibrary::UdpManager::ActualSendHelper(const unsigned char* data, int len, UdpIpAddress addr, int port)
{
    if (mParams.simulateOutgoingLossPercent > 0 && rand() % 100 < mParams.simulateOutgoingLossPercent)  // 0x005c71c0
        return;
    SockAddr sa;
    sa.family = 2;
    sa.addr = addr.mIp;
    sa.port = htons(port);   // 0x0056cf84
    sendto(mUdpSocket, data, len, 0, &sa, 16);   // 0x0056cfcc
}
#pragma optimize("y", on)
