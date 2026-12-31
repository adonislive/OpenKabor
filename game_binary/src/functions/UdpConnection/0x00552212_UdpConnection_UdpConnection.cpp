#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include <stdlib.h>  // rand (the real C runtime header)
// 0x00552212 UdpConnection::UdpConnection: the outgoing connection (Mac, 2003; our earlier name initializeNetworkConnection)

#include "UdpIpAddress.h"   // UdpLibrary::UdpIpAddress, ctor 0x005511e1
// 0x00552212
UdpLibrary::UdpConnection::UdpConnection(UdpLibrary::UdpManager* a, UdpIpAddress b, int c, int d)
{
    // (UDP: the base PriorityQueueMember / member mIp are built by the compiler from the class layout)
    Init(a, b.mIp, c); // 0x00552309
    mStatus = 0;   // negotiating
    mConnectAttemptTimeout = d;
    int id = rand() << 16 | rand();  // 0x005c71c0
    mConnectCode = id;
    GiveTime();
}
