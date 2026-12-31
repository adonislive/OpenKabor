#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "ChannelServerApi.h"   // data close-out: the dtor on the header class (0x0049c593); the compiler stores ??_7ChannelServerApi@@6B@ (0x005e79e4)

// 0x0049c593 ChannelServerApi_~ChannelServerApi

// 0x0049c593
ChannelServerApi::~ChannelServerApi()
{
    FreeChannelList();   // 0x0049c5fb
    int i = 0;
    if (mBuddyCount > 0) {
        do {
            ::operator delete(mBuddyList[i]);  // 0x005c63b3
            i++;
        } while (i < mBuddyCount);
    }
    SmartResize(mBuddyList, 0, 1);   // 0x0049ce41
    UdpLibrary::UdpConnection* conn = mConnection;
    if (conn) {
        conn->InternalDisconnect(0, 0, UdpLibrary::UdpConnection::cDisconnectReasonApplication);   // 0x005524e1
        conn = mConnection;
        conn->Release(); // 0x0049cc96
    }
    mManager->Release();   // 0x0049cb15
}
