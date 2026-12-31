#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
// 0x005524c7 UdpConnection::PortUnreachable (2003; our earlier name closeConnectionIfActive)
// 0x005524c7
void UdpLibrary::UdpConnection::PortUnreachable()
{
    int zero = 0;
    if (mUdpManager->mParams.processIcmpErrors && mStatus) {
        InternalDisconnect(zero, 1, cDisconnectReasonIcmpError);   // 0x005524e1
    }
}
