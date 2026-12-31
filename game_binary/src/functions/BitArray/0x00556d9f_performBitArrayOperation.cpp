// 0x00556d9f performBitArrayOperation
// Pattern: Creator local with extern dtor + return by value -> __EH_prolog SEH frame

struct BitArr_m {
    void MultiplyBitArraysAndStore(BitArr_m* first, BitArr_m* second);   // 0x0055697e
};

struct Creator {
    BitArr_m* pObj;
    int field4;
    Creator(int initFlag, int initParam);          // 0x00556b47 createAndInitializeObject
    Creator(const Creator& src);               // 0x00556b7c copyObjectReference
    ~Creator();                                    // 0x00556bf1 decrementReferenceCount
};

Creator operator&(const Creator& left, const Creator& right)   // 0x00556d9f performBitArrayOperation (was the free stand-in g_0x00556d9f on BitArrayHolder_BAO pointers: 0x00556f16 calls it as &)
{
    Creator local(0, 0);
    local.pObj->MultiplyBitArraysAndStore(left.pObj, right.pObj);   // 0x0055697e
    local.field4 = left.field4 ^ right.field4;
    return local;
}
