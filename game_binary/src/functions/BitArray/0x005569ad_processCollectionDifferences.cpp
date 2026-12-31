#include "SoundManager.h"

// 0x005569ad processCollectionDifferences
// member function, this=EDI, RET 12 (3 stack params), SEH __EH_prolog cookie 0x5db71c
// Two local Collection objects with ctor/dtor at [EBP-0x1c] and [EBP-0x2c]

struct BitArr {   // definer's declaration (?compareCollections@BitArr@@QAEHPAU1@@Z, compareCollections)
    int compareCollections(BitArr* other);   // 0x0055670e
};
struct BitArray {   // definers' declarations (0x00556768 / 0x005567a3, shiftBitArrayLeft / Right)
    void shiftLeftOne();   // 0x00556768
    void shiftRightOne();   // 0x005567a3
};
struct BitArray_bm1 {   // definers' declarations (0x0055683f / 0x005568ae)
    void addBitArrays(BitArray_bm1* sourceArray);
    void subtractBitArrays(BitArray_bm1* other);
};
struct BitArrayInit_bm1_t {   // definer's declaration (?initializeBitArrayWithFlag@BitArrayInit_bm1_t@@QAEXH@Z)
    void initializeBitArrayWithFlag(int flagVal);   // 0x00556900
};
struct BitArray_cba {   // definer's declaration (?copyBitArray@BitArray_cba@@QAEXPAU1@@Z, copyBitArray)
    void copyBitArray(BitArray_cba* source);   // 0x0055693f
};

struct Collection {
    void* ptr;       // 0x00
    int field4;      // 0x04
    int field8;      // 0x08
    int size;        // 0x0c

    void DestroyCollection();              // 0x0055646d; dtor: freeMemoryIfNotNull

    Collection();     // 0x0055696e (was an inline explicit call of initCollection2_t)
    ~Collection();    // 0x0055646d

    void processCollectionDifferences(void* a, Collection* b, Collection* c);   // 0x005569ad
};

// Link-steering item, NOT recovered source: eqgame's unwind of the two locals jumps to
// 0x00556a8f (a jmp to ~Collection, the shape of a member-less derived class's implicit dtor), the main code calls
// ~Collection 0x0055646d directly; so the locals are a derived type whose dtor copy is de-defined onto 0x00556a8f's.
struct tu_context_005569ad_1 : Collection {};

void Collection::processCollectionDifferences(void* a, Collection* b, Collection* c)   // 0x005569ad
{
    ((BitArrayInit_bm1_t*)this)->initializeBitArrayWithFlag(0);   // 0x00556900
    ((BitArray_cba*)c)->copyBitArray((BitArray_cba*)a);   // 0x0055693f

    tu_context_005569ad_1 local1;
    tu_context_005569ad_1 local2;

    ((BitArray_cba*)&local1)->copyBitArray((BitArray_cba*)b);   // 0x0055693f
    ((BitArrayInit_bm1_t*)&local2)->initializeBitArrayWithFlag(1);   // 0x00556900

    while (((BitArr*)c)->compareCollections((BitArr*)&local1) > 0) {   // 0x0055670e
        ((BitArray*)&local1)->shiftLeftOne();   // 0x00556768
        ((BitArray*)&local2)->shiftLeftOne();   // 0x00556768
    }

    while (((BitArr*)c)->compareCollections((BitArr*)b) >= 0) {   // 0x0055670e
        while (((BitArr*)c)->compareCollections((BitArr*)&local1) < 0) {   // 0x0055670e
            ((BitArray*)&local1)->shiftRightOne();   // 0x005567a3
            ((BitArray*)&local2)->shiftRightOne();   // 0x005567a3
        }
        ((BitArray_bm1*)c)->subtractBitArrays((BitArray_bm1*)&local1);   // 0x005568ae
        ((BitArray_bm1*)this)->addBitArrays((BitArray_bm1*)&local2);   // 0x0055683f
    }
}
