
// 0x0055728a BitArrayContext_ProcessBitArrayOperations
// member function, 2 stack args (RET 8), EBP frame, callee-saves EBX/ESI/EDI

struct BitArr_m;

struct ObjRef {
    BitArr_m* ptr;
    int field4;
};

struct BitArr_m {
    int GetBitArraySize();   // 0x005566e6
    void multiplyBitArrays(BitArr_m* leftArray, BitArr_m* rightArray, unsigned resultBitLength);   // 0x00556529 (definer's parameter types)
};
struct BitArr_sbr {   // definer's declaration (?ShiftBitArrayRight@BitArr_sbr@@QAEXI@Z, ShiftBitArrayRight)
    void ShiftBitArrayRight(unsigned shift);   // 0x005567d8
};
struct Creator {   // definers' declarations (0x00556c15 / 0x00556ca9 mergeCollections)
    Creator* mergeCollections(Creator* other);   // 0x00556c15
    Creator* subtractCollections(Creator* other);   // 0x00556ca9
};

struct CmpHolder {
    BitArr_m* ptr;
    int field4;
};

struct CmpObj;
int __cdecl BitArray_NeedsMergeCheck(CmpObj* obj, ObjRef* refObj);   // definer's C++ declaration; 0x00557307

struct BitArrCtx {
    char pad_00[0x10];
    ObjRef m10;     // [+0x10]
    ObjRef m18;     // [+0x18]
    ObjRef m20;     // [+0x20]
    ObjRef m28;     // [+0x28]
    int m30;        // [+0x30]

    void ProcessBitArrayOperations(CmpHolder* destPtr, ObjRef* sourcePtr);   // 0x0055728a
};

void BitArrCtx::ProcessBitArrayOperations(CmpHolder* destPtr, ObjRef* sourcePtr)   // 0x0055728a
{
    m20.ptr->multiplyBitArrays(destPtr->ptr, sourcePtr->ptr, m30 << 1);   // 0x00556529
    m28.ptr->multiplyBitArrays(m20.ptr, m18.ptr, m30);   // 0x00556529
    destPtr->ptr->multiplyBitArrays(m28.ptr, m10.ptr, m30 << 1);   // 0x00556529
    ((Creator*)destPtr)->mergeCollections((Creator*)&m20);   // 0x00556c15
    ((BitArr_sbr*)destPtr->ptr)->ShiftBitArrayRight(m30);   // 0x005567d8
    if (BitArray_NeedsMergeCheck((CmpObj*)(destPtr), &m10)) {   // 0x00557307
        ((Creator*)destPtr)->subtractCollections((Creator*)&m10);   // 0x00556ca9
    }
}
