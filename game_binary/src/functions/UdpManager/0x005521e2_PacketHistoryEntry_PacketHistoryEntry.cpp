#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x005521e2 UdpManager::PacketHistoryEntry::PacketHistoryEntry (2003; our earlier name initializeBuffer)
// member function, 1 stack arg (int size), RET 4, returns this
// The compiler builds mIp (0x5511e1), then the buffer, then clears mPort and mLen

#include "UdpIpAddress.h"   // UdpLibrary::UdpIpAddress, ctor 0x005511e1
// 0x005521e2
UdpLibrary::UdpManager::PacketHistoryEntry::PacketHistoryEntry(int size)
{
    // (UDP: the member mIp is built by the compiler from the class layout)
    mBuffer = (unsigned char*)::operator new(size);  // 0x005c675d
    mPort = 0;
    mLen = 0;
}
