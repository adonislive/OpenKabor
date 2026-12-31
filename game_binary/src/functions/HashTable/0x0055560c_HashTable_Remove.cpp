#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "HashTable.h"   // UdpLibrary::HashTable (UDP)

// 0x0055560c HashTable<UdpConnection*>::Remove (2003 hashtable.hpp): direct array indexing

struct HashTable_rm {
    int* buckets;
    unsigned int numBuckets;
    int totalEntries;
    int occupiedBuckets;

};

namespace UdpLibrary {
class UdpConnection;
// 0x0055560c
template<> bool HashTable<UdpLibrary::UdpConnection*>::Remove(UdpLibrary::UdpConnection*& itemPtr, int hashValue)   // UDP; 0x0055560c
{
    unsigned int idx = hashValue % ((HashTable_rm*)this)->numBuckets;
    int** prevPtr = (int**)&((HashTable_rm*)this)->buckets[idx];
    int* node = (int*)((HashTable_rm*)this)->buckets[idx];

    for (; node; prevPtr = (int**)&node[2], node = (int*)node[2]) {
        if (*node == *(int*)&itemPtr && (unsigned int)node[1] == (unsigned int)hashValue) {
            *prevPtr = (int*)node[2];
            ::operator delete(node);  // 0x005c63b3
            ((HashTable_rm*)this)->totalEntries--;
            if (((HashTable_rm*)this)->buckets[idx] == 0)
                ((HashTable_rm*)this)->occupiedBuckets--;
            return 1;
        }
    }
    return 0;
}
}   // namespace UdpLibrary
