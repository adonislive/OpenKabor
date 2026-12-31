#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "UdpConnectionHandler.h"

// 0x00552ae9 UdpConnection::CallbackRoutePacket
// 0x00552ae9
void UdpLibrary::UdpConnection::CallbackRoutePacket(const unsigned char* data, int size)
{
    if (mStatus == 1) {   // delivered only while connected
        mUdpManager->mApplicationPacketsReceived++;
        mApplicationPacketsReceived++;
        if (mHandler) {
            mHandler->OnRoutePacket(this, data, size);   // slot 0: ChannelServerApi::OnRoutePacket 0x0049c6c7
        }
    }
}
