struct Collection {   // the collection class: ctor 0x0055696e, dtor 0x0055646d
    int pad[4];
    Collection();
    ~Collection();
    void processCollectionDifferences(void* a, Collection* b, Collection* c);   // 0x005569ad; definer's declaration (?processCollectionDifferences@Collection@@QAEXPAXPAU1@1@Z)
};
// 0x00556e94 processCollectionAndCopyReference
// NRVO return-by-value. [ebp-0x10] is the NRVO state var, NOT obj.field_8.
// copyObjectReference (0x00556b7c) is the return type's ctor building the RVO slot.


struct Creator {   // the ref-counted value class (BitArray family)
    int field_0;
    int field_4;
    Creator(int a, int b);         // 0x00556b47
    Creator(const Creator& src);   // 0x00556b7c
    ~Creator();                    // 0x00556bf1
};

// Link-steering item, NOT recovered source: eqgame's unwind of col jumps to 0x00556a8f
// (a jmp to ~Collection), the main code calls ~Collection 0x0055646d; col is a derived type whose dtor copy is de-defined.
struct tu_context_00556e94_1 : Collection {};

Creator modulo(const Creator& a, const Creator& b)   // 0x00556e94
{
    Creator obj(0, 0);
    tu_context_00556e94_1 col;
    ((Collection*)(&col))->processCollectionDifferences((void*)a.field_0, (Collection*)b.field_0, (Collection*)(obj.field_0));   // 0x005569ad
    obj.field_4 = a.field_4;
    return Creator(obj);
}
