#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpManager.h"
#include "PooledLogicalPacket.h"

// 0x005550d6 UdpLibrary::PooledLogicalPacket::Release (label was NetworkConnection_CleanupNetworkConnection)
// UDP: was stub_nc_cleanup::g_0x005550d6; slot 1 of the PooledLogicalPacket vtable 0x005e8ee0
//. At reference count 1 the packet goes back to its manager (+0x14, 2003 mUdpManager) via
// 0x00551679, then LogicalPacket::Release 0x00554f67 -- the 2003 PooledLogicalPacket::Release.

// 0x005550d6
void UdpLibrary::PooledLogicalPacket::Release() const
{
    if (mRefCount == 1) {
        UdpLibrary::UdpManager* manager = mUdpManager;
        if (manager) manager->PoolReturn(const_cast<PooledLogicalPacket*>(this)); // 0x00551679 (Release is const, as in 2003)
    }
    LogicalPacket::Release();   // 0x00554f67
}
