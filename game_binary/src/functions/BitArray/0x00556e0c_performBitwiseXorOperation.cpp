// 0x00556e0c performBitwiseXorOperation
// Twin-structured (0x00556d9f): Creator local + extra Collection, return by value -> __EH_prolog SEH

struct Collection {
    void processCollectionDifferences(void* a, Collection* b, Collection* c);   // 0x005569ad; definer's declaration (?processCollectionDifferences@Collection@@QAEXPAXPAU1@1@Z)
    char pad[16];
    Collection();        // 0x0055696e initializeCollection
    ~Collection();       // 0x0055646d freeMemoryIfNotNull
};

struct BitArr_m {
    void processCollectionDifferences(BitArr_m* first, BitArr_m* second, Collection* col);  // 0x005569ad; processCollectionDifferences
};

struct Creator {
    BitArr_m* pObj;
    int field4;
    Creator(int initFlag, int initParam);          // 0x00556b47 createAndInitializeObject
    Creator(const Creator& src);               // 0x00556b7c copyObjectReference
    ~Creator();                                    // 0x00556bf1 decrementReferenceCount
};

// Link-steering item, NOT recovered source: eqgame's unwind of col jumps to 0x00556a8f
// (a jmp to ~Collection), the main code calls ~Collection 0x0055646d; col is a derived type whose dtor copy is de-defined.
struct tu_context_00556e0c_1 : Collection {};

Creator operator^(const Creator& a, const Creator& b)   // 0x00556e0c performBitwiseXorOperation (was the free stand-in g_0x00556e0c on Holder pointers: 0x00556f16 calls it as ^)
{
    Creator local(0, 0);
    tu_context_00556e0c_1 col;
    ((Collection*)(local.pObj))->processCollectionDifferences(a.pObj, (Collection*)(b.pObj), &col);   // 0x005569ad
    local.field4 = a.field4 ^ b.field4;
    return local;
}
