struct stub_005566e6 { int GetBitArraySize(); };   // 0x005566e6; definer's declaration (?GetBitArraySize@stub_005566e6@@QAEHXZ)
struct BitArr_ibs { int IsBitSet(unsigned int bitIndex); };   // 0x005566c2; definer's declaration (?IsBitSet@BitArr_ibs@@QAEHI@Z)
// 0x0055732d BitArrayContext_ProcessBitArrayAndCleanup
// member function, this=ESI, RET 0xc (hidden ret + 2 params), __EH_prolog SEH frame
// Returns 8-byte ref-counted object by value (NRVO into hidden ret param1)

struct BitArr_m {
    int GetBitArraySize();                 // 0x005566e6; GetBitArraySize (member function, no args)
    int IsBitSet(unsigned int i);   // 0x005566c2; IsBitSet (member function, 1 arg)
};

struct Creator {   // the ref-counted value class (BitArray family)
    BitArr_m* ptr;
    int field4;
    Creator(const Creator& src);            // 0x00556b7c copyObjectReference
    ~Creator();                             // 0x00556bf1
};

Creator operator|(const Creator& src, const Creator& merge);   // 0x00556d46 copyAndProcessObject
Creator operator&(const Creator& left, const Creator& right);   // 0x00556d9f performBitArrayOperation
Creator modulo(const Creator& a, const Creator& b);   // 0x00556e94 processCollectionAndCopyReference

struct CmpHolder;
struct ObjRef;
struct BitArrCtx {
    Creator m00;      // 0x00
    Creator m08;      // 0x08
    Creator m10;      // 0x10
    void ProcessBitArrayOperations(CmpHolder* destPtr, ObjRef* sourcePtr);  // 0x0055728a ProcessBitArrayOperations (the definer's parameter types)
    Creator ProcessBitArrayAndCleanup(Creator* base, Creator* exponent);   // 0x0055732d
};

Creator BitArrCtx::ProcessBitArrayAndCleanup(Creator* base, Creator* exponent)   // 0x0055732d
{
    Creator c = m00 | m10;   // 0x00556d46
    Creator d = modulo(*base & m00, m10);   // 0x00556d9f, 0x00556e94

    int count = ((stub_005566e6*)(exponent->ptr))->GetBitArraySize();   // 0x005566e6
    int i = 0;
    while (true) {
        if (((BitArr_ibs*)(exponent->ptr))->IsBitSet(i)) {   // 0x005566c2
            this->ProcessBitArrayOperations((CmpHolder*)&c, (ObjRef*)&d);   // 0x0055728a
        }
        i++;
        if (i == count)
            break;
        this->ProcessBitArrayOperations((CmpHolder*)&d, (ObjRef*)&d);   // 0x0055728a
    }

    return modulo(c & m08, m10);   // 0x00556d9f, 0x00556e94
}
