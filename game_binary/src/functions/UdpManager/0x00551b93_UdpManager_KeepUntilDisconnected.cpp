// 0x00551b93 UdpManager::KeepUntilDisconnected (Mac, 2003; our earlier name ConnectionManager_AddConnectionToList)
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)

// member function, 1 stack arg (connection pointer)
// Original uses ADD ECX,0x144 to pre-adjust this, then [ECX] for head access
// and INC [EAX+0x1c] for refcount increment
// 0x00551b93
void UdpLibrary::UdpManager::KeepUntilDisconnected(UdpConnection* con)
{
    UdpConnection** pHead = &mDisconnectPendingList;
    con->mRefCount++;
    con->mDisconnectPendingNextConnection = *pHead;
    *pHead = con;
}
