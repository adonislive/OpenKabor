
struct BitArray_cba { void copyBitArray(BitArray_cba* source); };   // 0x0055693f; definer's declaration (?copyBitArray@BitArray_cba@@QAEXPAU1@@Z)
// 0x00556a94 ensureUniqueCollectionInstance
// member function, ECX=this (ptr to collection ptr), no stack args (plain RET)
// PUSH ESI; MOV ESI,ECX
// operator_new(0x10) - cdecl
// initializeCollection 0x0055696e - member function, ECX=mem, plain RET, returns ptr in EAX
// copyBitArray 0x0055693f - member function, ECX=newColl, 1 stack arg (source), RET 4

struct Collection_0x556a94 {
    char pad0[0x0c];
    int refCount;    // +0x0c
    void copyBitArray(Collection_0x556a94* source);
};


inline void* operator new(unsigned int, void* where) { return where; }   // placement form (no throw spec: no null test)
struct Collection {   // definer's declaration (??0initCollection2_t@@QAE@XZ, 0x0055696e; 0x10 bytes)
    char pad[0xc]; int field_c;
    Collection();
};

struct CollectionHolder_0x556a94 {
    Collection_0x556a94* collection;
    void ensureUniqueCollectionInstance();
};

void CollectionHolder_0x556a94::ensureUniqueCollectionInstance()
{
    Collection_0x556a94* coll = collection;
    int rc = coll->refCount;
    if (rc != 0) {
        coll->refCount = rc - 1;
        void* mem = ::operator new(0x10);  // 0x005c675d
        Collection_0x556a94* newColl;
        if (mem) {
            newColl = (Collection_0x556a94*) new (mem) Collection;   // ctor 0x0055696e (placement new into mem)
        } else {
            newColl = 0;
        }
        ((BitArray_cba*)(newColl))->copyBitArray((BitArray_cba*)(collection));   // 0x0055693f
        collection = newColl;
    }
}
