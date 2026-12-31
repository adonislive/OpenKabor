#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x0055246d UdpConnection::~UdpConnection (Mac, 2003; our earlier name cleanupNetworkConnection)

// 0x0055246d
UdpLibrary::UdpConnection::~UdpConnection()
{
    if (mUdpManager != 0) {
        InternalDisconnect(0, 0, mDisconnectReason);
    }

    UdpReliableChannel** p = &mChannel[0];
    int count = 4;
    do {
        UdpReliableChannel* item = *p;
        if (item != 0) {
            item->~UdpReliableChannel(); // 0x00554455
            operator delete(item); // g_005c63b3
        }
        p++;
        count--;
    } while (count != 0);

    operator delete(mMultiBufferData); // g_005c63b3
    operator delete(mEncryptXorBuffer); // g_005c63b3
}
