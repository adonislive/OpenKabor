#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "HashTable.h"   // UdpLibrary::HashTable (UDP)

// 0x005555c1 HashTable<UdpConnection*>::Insert (2003 hashtable.hpp)
// member function, RET 8

struct HashTable_c1 {
    int* buckets;
    unsigned int numBuckets;
    int totalEntries;
    int occupiedBuckets;
};

namespace UdpLibrary {
class UdpConnection;
// 0x005555c1
template<> void HashTable<UdpLibrary::UdpConnection*>::Insert(UdpLibrary::UdpConnection*& entryType, int hashValue)   // UDP; 0x005555c1
{
    int* newEntry = (int*)::operator new(0xc);  // 0x005c675d
    newEntry[0] = *(int*)&entryType;
    newEntry[1] = hashValue;
    unsigned int bucketIndex = hashValue % ((HashTable_c1*)this)->numBuckets;
    int* existing = (int*)((HashTable_c1*)this)->buckets[bucketIndex];
    if (existing == 0) {
        newEntry[2] = 0;
        ((HashTable_c1*)this)->buckets[bucketIndex] = (int)newEntry;
        ((HashTable_c1*)this)->occupiedBuckets++;
    } else {
        newEntry[2] = (int)existing;
        ((HashTable_c1*)this)->buckets[bucketIndex] = (int)newEntry;
    }
    ((HashTable_c1*)this)->totalEntries++;
}
}   // namespace UdpLibrary
