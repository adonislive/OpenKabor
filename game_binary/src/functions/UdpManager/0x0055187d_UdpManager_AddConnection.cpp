// 0x0055187d UdpManager::AddConnection
#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "HashTable.h"   // UdpLibrary::HashTable (UDP)

#pragma optimize("y", off)

// 0x0055187d
void UdpLibrary::UdpManager::AddConnection(UdpConnection* con)
{
    // con is the parameter itself: Insert takes its address
    con->mNextConnection = mConnectionList;
    con->mPrevConnection = 0;
    if (mConnectionList != 0) {
        mConnectionList->mPrevConnection = con;
    }
    mConnectionListCount++;
    mConnectionList = con;
    HashTable<UdpConnection*>* ht = mAddressHashTable;
    UdpIpAddress ipa = con->mIp;
    int id1 = ipa.mIp;
    int id2 = con->mPort;
    ht->Insert(con, (id2 ^ id1) & 0x7FFFFFFF);
}
