// 0x005517f9 UdpManager::RemoveConnection (Mac, 2003; our earlier name ConnectionManager_RemoveConnectionFromList)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "HashTable.h"   // UdpLibrary::HashTable (UDP)

// member function, 1 stack arg (connection pointer), EBP frame
// Both calls are member functions: ECX = the object, then the stack args
#include "UdpManager.h"
#include "PriorityQueue.h"
// 0x005517f9
void UdpLibrary::UdpManager::RemoveConnection(UdpConnection* con)
{
    // con is the parameter itself: Remove takes its address
    mConnectionListCount--;
    if (con->mPrevConnection != 0) {
        con->mPrevConnection->mNextConnection = con->mNextConnection;
    }
    if (con->mNextConnection != 0) {
        con->mNextConnection->mPrevConnection = con->mPrevConnection;
    }
    if (mConnectionList == con) {
        mConnectionList = con->mNextConnection;
    }
    con->mNextConnection = 0;
    con->mPrevConnection = 0;
    if (mPriorityQueue) {
        mPriorityQueue->Remove(con); // 0x0055553c
    }
    UdpIpAddress ipa = con->mIp;
    int ip = ipa.mIp;
    int hash = con->mPort ^ ip;
    hash &= 0x7FFFFFFF;
    mAddressHashTable->Remove(con, hash);
}
