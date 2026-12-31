#include "UdpManager.h"   // UdpLibrary (UDP)
#include "UdpConnection.h"   // UdpLibrary (UDP)
#include "UdpReliableChannel.h"   // UdpLibrary (UDP)
#include "HashTable.h"   // UdpLibrary::HashTable (UDP)

// 0x00555586 HashTable<UdpConnection*>::~HashTable (2003 hashtable.hpp; our earlier name HashTable_CleanupHashTable)


struct HashTableNode_0x00555586 {
    int field_0;
    int field_4;
    HashTableNode_0x00555586* next;
};

struct HashTable_0x00555586 {
    HashTableNode_0x00555586** buckets;
    int numBuckets;
    int count;

};

namespace UdpLibrary {
class UdpConnection;
// 0x00555586
template<> HashTable<UdpLibrary::UdpConnection*>::~HashTable()   // UDP; 0x00555586
{
    int i = 0;
    if (i < ((HashTable_0x00555586*)this)->numBuckets) {
        do {
            if (((HashTable_0x00555586*)this)->count <= 0) break;
            HashTableNode_0x00555586* node = ((HashTable_0x00555586*)this)->buckets[i];
            while (node) {
                HashTableNode_0x00555586* temp = node;
                node = node->next;
                ::operator delete(temp);  // 0x005c63b3
            }
            i++;
        } while (i < ((HashTable_0x00555586*)this)->numBuckets);
    }
    ::operator delete(((HashTable_0x00555586*)this)->buckets);  // 0x005c63b3
}
}   // namespace UdpLibrary
