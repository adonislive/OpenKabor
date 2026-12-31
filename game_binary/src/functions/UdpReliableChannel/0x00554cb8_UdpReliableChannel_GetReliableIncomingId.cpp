#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x00554cb8 UdpReliableChannel::GetReliableIncomingId

// 0x00554cb8
int UdpLibrary::UdpReliableChannel::GetReliableIncomingId(int receivedSequence) const
{
    int current = mReliableIncomingId;
    int normalized = (current & (int)0xFFFF0000) | receivedSequence;
    if (normalized < current - 30000)
        normalized += 0x10000;
    if (normalized > current + 30000)
        normalized -= 0x10000;
    return normalized;
}
