#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x00552101 UdpManager::CreatePacket (Mac, 2003; our earlier name createPacketHandler)
// Source shape: mPoolAvailable-- comes after the load and store of handler->mAvailableNext. ECX still holds
// &mPoolAvailable at the load, so the next pointer goes to EDI and the count's store falls between that load and
// store, as in the original; with the decrement first, the next pointer goes to ECX.

void* operator new(unsigned int);

// UDP: this function is the 2003 UdpManager::CreatePacket (pool pop / new pooled packet / SetData).
#include "PooledLogicalPacket.h"
#include "UdpMisc.h"   // UdpLibrary::UdpMisc::CreateQuickLogicalPacket 0x0055533e (UDP)

// 0x00552101
UdpLibrary::LogicalPacket* UdpLibrary::UdpManager::CreatePacket(const void* p1, int p2, const void* p3, int p4)
{
    UdpLibrary::PooledLogicalPacket* handler;
    if (mParams.pooledPacketMax > 0 && p2 + p4 <= mParams.pooledPacketSize) {
        if (mPoolAvailable > 0) {
            handler = mPoolAvailableRoot;
            mPoolAvailableRoot = handler->mAvailableNext;
            mPoolAvailable--;
            handler->SetData(p1, p2, p3, p4); // 0x005550f5
            return handler;
        }
        if (mPoolCreated < mParams.pooledPacketMax) {
            mPoolCreated++;
            handler = new UdpLibrary::PooledLogicalPacket(this, mParams.pooledPacketSize);   // 0x0055502a
            handler->mCreatedNext = mPoolCreatedRoot;
            mPoolCreatedRoot = handler;
            handler->SetData(p1, p2, p3, p4); // 0x005550f5
            return handler;
        }
    }
    return UdpLibrary::UdpMisc::CreateQuickLogicalPacket(p1, p2, p3, p4);   // 0x0055533e
}
