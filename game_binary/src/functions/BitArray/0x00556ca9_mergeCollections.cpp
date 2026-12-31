// 0x00556ca9 mergeCollections
// Twin of 0x00556c15: inverted first compare (!=) + post-recursion field4 = 1 - field4

struct BitArr_m {
    char unused;
};
struct BitArr {   // definer's declaration (?compareCollections@BitArr@@QAEHPAU1@@Z, compareCollections)
    int compareCollections(BitArr* other);   // 0x0055670e
};
struct BitArray_bm1 {   // definers' declarations (0x0055683f / 0x005568ae)
    void addBitArrays(BitArray_bm1* sourceArray);
    void subtractBitArrays(BitArray_bm1* other);
};
struct CollectionHolder_0x556a94 {   // definer's declaration (?ensureUniqueCollectionInstance@CollectionHolder_0x556a94@@QAEXXZ)
    void ensureUniqueCollectionInstance();
};
struct Creator {   // the ref-counted value class (BitArray family): ctor 0x00556b47, copy 0x00556b7c, = 0x00556b92, dtor 0x00556bf1
    BitArr_m* ptr;      // +0 collection
    int field4;         // +4 count
    Creator(const Creator& src);          // 0x00556b7c copyObjectReference (copy ctor)
    ~Creator();                           // 0x00556bf1 decrementReferenceCount
    Creator& operator=(Creator rhs);      // 0x00556b92
    Creator* subtractCollections(Creator* other);    // 0x00556ca9; mergeCollections (this function)
};

Creator* Creator::subtractCollections(Creator* other)   // 0x00556ca9
{
    if (field4 != other->field4) {
        ((CollectionHolder_0x556a94*)this)->ensureUniqueCollectionInstance();   // 0x00556a94
        ((BitArray_bm1*)ptr)->addBitArrays((BitArray_bm1*)other->ptr);   // 0x0055683f
    } else if (((BitArr*)ptr)->compareCollections((BitArr*)other->ptr) >= 0) {   // 0x0055670e
        ((CollectionHolder_0x556a94*)this)->ensureUniqueCollectionInstance();   // 0x00556a94
        ((BitArray_bm1*)ptr)->subtractBitArrays((BitArray_bm1*)other->ptr);   // 0x005568ae
    } else {
        Creator local(*this);
        *this = *other;   // 0x00556b92 Creator::operator=(Creator), the by-value argument copied by 0x00556b7c
        subtractCollections(&local);   // 0x00556ca9
        field4 = 1 - field4;
    }
    return this;
}
