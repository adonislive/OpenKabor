#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "HashTable.h"   // UdpLibrary::HashTable (UDP)

// 0x0055209d UdpManager::AddressGetConnection (2003; our earlier name findNetworkConnectionByAddressAndPort)
// Source shape: the miss is the last return (`return 0;` after the while loop), so it falls through to the epilog and
// the hit's return jumps over it, as in the original.

#include "UdpManager.h"
// 0x0055209d
UdpLibrary::UdpConnection* UdpLibrary::UdpManager::AddressGetConnection(UdpIpAddress ip, int port) const
{
    unsigned int hash = (ip.mIp ^ port) & 0x7FFFFFFF;
    HashTable<UdpConnection*>::HashTableEntry* entry = mAddressHashTable->mTable[hash % mAddressHashTable->mTableSize];

    while (1) {
        if (entry == 0) goto LAB_5520d2;
        if (entry->hashValue == hash) goto LAB_5520d4;
        entry = entry->nextEntry;
    }
LAB_5520d2:
    entry = 0;
LAB_5520d4:
    while (entry != 0) {
        if (entry->obj->mIp.mIp == ip.mIp &&
            entry->obj->mPort == port)
        {
            return entry->obj;
        }
        unsigned int saved_key = entry->hashValue;
        do {
            entry = entry->nextEntry;
            if (entry == 0) goto LAB_5520d2;
        } while (entry->hashValue != saved_key);
    }
    return 0;
}
