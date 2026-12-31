#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "HashTable.h"   // UdpLibrary::HashTable (UDP)

// 0x005558a9 HashTable<UdpConnection*>::Resize (2003 hashtable.hpp; our earlier name HashTable_RebuildHashTable)
// member function, RET 4. Rehashes all entries into the newly sized table.

#include <string.h>  // memset (the real C runtime header)
#pragma optimize("s", on)
#pragma optimize("y", off)

// UdpLibrary::NextPrime 0x0055594d (HashTable.h)

struct HashEntry {
    int data;
    unsigned int hash;
    HashEntry* next;
};

struct HashTable_rb {
    HashEntry** buckets;
    unsigned int numBuckets;
    int totalEntries;
    int occupiedBuckets;
};

namespace UdpLibrary {
class UdpConnection;
// 0x005558a9
template<> void HashTable<UdpLibrary::UdpConnection*>::Resize(int sourceTable)   // UDP; 0x005558a9
{
    HashEntry** oldBuckets = ((HashTable_rb*)this)->buckets;
    int oldTableSize = (int)((HashTable_rb*)this)->numBuckets;
    ((HashTable_rb*)this)->numBuckets = (unsigned int)NextPrime(sourceTable);
    HashEntry** newBuckets = (HashEntry**)::operator new(((HashTable_rb*)this)->numBuckets * 4);  // 0x005c675d
    ((HashTable_rb*)this)->buckets = newBuckets;
    memset(newBuckets, 0, ((HashTable_rb*)this)->numBuckets * 4);  // 0x005c6810
    ((HashTable_rb*)this)->occupiedBuckets = 0;
    if (((HashTable_rb*)this)->totalEntries > 0 && oldTableSize > 0) {
        HashEntry** walker = oldBuckets;
        while (oldTableSize != 0) {
            HashEntry* node = *walker;
            while (node != 0) {
                HashEntry* current = node;
                node = current->next;
                unsigned int bucketIndex = current->hash % ((HashTable_rb*)this)->numBuckets;
                if (((HashTable_rb*)this)->buckets[bucketIndex] == 0) {
                    current->next = 0;
                    ((HashTable_rb*)this)->buckets[bucketIndex] = current;
                    ((HashTable_rb*)this)->occupiedBuckets++;
                } else {
                    current->next = ((HashTable_rb*)this)->buckets[bucketIndex];
                    ((HashTable_rb*)this)->buckets[bucketIndex] = current;
                }
            }
            ++walker;
            --oldTableSize;
        }
    }
    ::operator delete(oldBuckets);  // 0x005c63b3
}
}   // namespace UdpLibrary
#pragma optimize("", on)
