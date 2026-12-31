// 0x00551679 UdpManager::PoolReturn
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpManager.h"
#include "PooledLogicalPacket.h"
// 0x00551679
void UdpLibrary::UdpManager::PoolReturn(PooledLogicalPacket* packet)
{
    PooledLogicalPacket* p = packet;   // the packet going back to the pool
    p->AddRef();
    mPoolAvailable++;
    p->mAvailableNext = mPoolAvailableRoot;
    mPoolAvailableRoot = p;
}
