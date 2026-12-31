#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// 0x005517cb UdpManager::ProcessDisconnectPending (Mac, 2003; our earlier name cleanupDisconnectedNetworkConnections)

// 0x005517cb
void UdpLibrary::UdpManager::ProcessDisconnectPending()
{
    UdpConnection* node = mDisconnectPendingList;
    UdpConnection** pp = &mDisconnectPendingList;
    while (node) {
        if (node->mStatus == 2) {   // disconnected: off the list and released
            *pp = node->mDisconnectPendingNextConnection;
            node->mDisconnectPendingNextConnection = 0;
            node->Release(); // 0x0049cc96
        } else {
            pp = &node->mDisconnectPendingNextConnection;
        }
        node = *pp;
    }
}
