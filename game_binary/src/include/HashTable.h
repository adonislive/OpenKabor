// HashTable.h -- UdpLibrary's hash table (source UDP).
// The 2003 UdpLibrary source's hashtable.hpp: the non-intrusive class template HashTable<T> (a 12-byte entry per
// object: obj, hashValue, nextEntry), which TAKP's 2002 UdpManager uses (the Mac build has the later intrusive
// ObjectHashTable), and the free helpers IsPrime / NextPrime (Mac: UdpLibrary::IsPrime's static sPrimeTab). eqgame
// has one instantiation, HashTable<UdpConnection*>; its members are explicit specializations, one per file
// (template form). Layout from the definers (0x10 bytes). The game's own HashTable template (
// #43) is a separate class and is not declared here.
#ifndef HASHTABLE_H
#define HASHTABLE_H

namespace UdpLibrary {

bool IsPrime(int value);                                    // 0x00555972
int NextPrime(int value);                                   // 0x0055594d

template<class T> class HashTable {
public:
    struct HashTableEntry {                                 // 0x0c bytes, one per object: Insert news it, Remove deletes it
        T               obj;                                // +0x00
        int             hashValue;                          // +0x04  the bucket is hashValue % mTableSize
        HashTableEntry* nextEntry;                          // +0x08  the next entry in the same bucket
    };

    HashTable(int hashSize) { mTable = 0; mTableSize = 0; mEntryCount = 0; mStatUsedSlots = 0; Resize(hashSize); }   // inline (2003): UdpManager's ctor news one
    ~HashTable();                                           // 0x00555586
    void Insert(T& obj, int hashValue);                     // 0x005555c1
    bool Remove(T& obj, int hashValue);                     // 0x0055560c
    void Resize(int hashSize);                              // 0x005558a9

    HashTableEntry** mTable;                                // +0x00  the buckets
    int    mTableSize;                                      // +0x04
    int    mEntryCount;                                     // +0x08
    int    mStatUsedSlots;                                  // +0x0c
};                                                          // 0x10 bytes

}   // namespace UdpLibrary

#endif // HASHTABLE_H