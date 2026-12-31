struct BitArray_get_t { int getBitArrayElement(unsigned int idx); };   // definer's declaration (?getBitArrayElement@BitArray_get_t@@QAEHI@Z)
// 0x0055693f copyBitArray
// member function, 1 stack param (RET 4)

struct BitArray_cba {
    int pad0;    // +0x0
    int pad4;    // +0x4
    int count;   // +0x8

    void resetBitArray();                // 0x0055645b; resetBitArray (member function, no stack params)
    void setBitArrayElement(int index, int value);  // 0x005564bf; setBitArrayElement (member function, 2 stack params)
    void copyBitArray(BitArray_cba* source);  // 0x0055693f; copyBitArray (member function, 1 stack param)
};

struct stub_0x0055645b { void resetBitArray(); };   // definer's declaration (?resetBitArray@stub_0x0055645b@@QAEXXZ)
struct BitArray { void setBitArrayElement(unsigned index, int value); };   // definer's declaration (?setBitArrayElement@BitArray@@QAEXIH@Z)
void BitArray_cba::copyBitArray(BitArray_cba* source)   // 0x0055693f
{
    ((stub_0x0055645b*)this)->resetBitArray();   // 0x0055645b
    int n = source->count;
    while (n) {
        n--;
        int value = ((BitArray_get_t*)(source))->getBitArrayElement(n); // 0x00556446
        ((BitArray*)this)->setBitArrayElement(n, value); // 0x005564bf
    }
}
