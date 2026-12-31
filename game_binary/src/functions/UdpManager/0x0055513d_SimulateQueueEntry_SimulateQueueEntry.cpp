#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x0055513d UdpManager::SimulateQueueEntry::SimulateQueueEntry (Mac, 2003; our earlier name initializeUdpPacketQueueEntry)
// member function, 4 stack args (RET 0x10)
#include <string.h>  // memcpy (the real C runtime header)

#include "UdpIpAddress.h"   // UdpLibrary::UdpIpAddress, ctor 0x005511e1
// 0x0055513d
UdpLibrary::UdpManager::SimulateQueueEntry::SimulateQueueEntry(const unsigned char* packetData, int packetSize, UdpIpAddress ipAddress, int port)
{
    // (UDP: the member mIp is built by the compiler from the class layout)
    void* buffer = ::operator new(packetSize);  // 0x005c675d
    mData = (unsigned char*)buffer;
    mDataLen = packetSize;
    memcpy(buffer, packetData, packetSize);  // 0x005c6c50
    mNext = 0;
    mIp.mIp = ipAddress.mIp;
    mPort = port;
}
