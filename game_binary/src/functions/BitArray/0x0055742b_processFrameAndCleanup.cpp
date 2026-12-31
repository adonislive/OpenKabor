struct Creator;
struct BitArrCtx { Creator ProcessBitArrayAndCleanup(Creator* base, Creator* exponent); };   // 0x0055732d; definer's declaration (?ProcessBitArrayAndCleanup@BitArrCtx@@QAE?AUBARef@@PAU2@0@Z)
// 0x0055742b processFrameAndCleanup

struct ObjRef_t {
    int a;
    int b;
};

struct Creator {   // the ref-counted value class (BitArray family; dtor 0x00556bf1)
    void* ptr;
    int field4;
    ~Creator();
};

struct Container_CORR {
    ObjRef_t base;
    ObjRef_t o8;
    ObjRef_t o10;
    ObjRef_t o18;
    ObjRef_t o20;
    ObjRef_t o28;
    int field30;
    Container_CORR(Creator* p1);                       // 0x00557157
    Creator ProcessBitArrayAndCleanup(Creator* pb, Creator* p3);  // 0x0055732d
    ~Container_CORR();                                  // 0x0055747e
};

Creator modPow(Creator* baseValue, Creator* exponent, ObjRef_t* modulus)   // 0x0055742b
{
    Container_CORR local((Creator*)modulus);   // 0x00557157
    return ((BitArrCtx*)(&local))->ProcessBitArrayAndCleanup(baseValue, exponent);   // 0x0055732d
}
