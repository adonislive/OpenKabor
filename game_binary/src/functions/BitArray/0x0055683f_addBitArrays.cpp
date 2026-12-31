
// 0x0055683f addBitArrays
// member function. Adds 'sourceArray' into 'this' (multi-word add with carry).

extern "C" int setBitArrayElement();   // 0x005564bf
extern "C" int resizeBitArray();   // 0x0055647b

struct BitArray_bm1 {
    char pad[8];
    unsigned int size;  // +0x8

    void setBitArrayElement(int index, int value);        // 0x005564bf; setBitArrayElement
    void resizeBitArray(unsigned int newSize);         // 0x0055647b; resizeBitArray
    void addBitArrays(BitArray_bm1* sourceArray);
};

struct BitArray_get_t { int getBitArrayElement(unsigned int idx); };   // definer's declaration (?getBitArrayElement@BitArray_get_t@@QAEHI@Z)
struct BitArr_5564 { void resizeBitArray(unsigned int newCapacity); };   // 0x0055647b; definer's declaration (?resizeBitArray@BitArr_5564@@QAEXI@Z)
struct BitArray { void setBitArrayElement(unsigned index, int value); };   // definer's declaration (?setBitArrayElement@BitArray@@QAEXIH@Z)
void BitArray_bm1::addBitArrays(BitArray_bm1* sourceArray)
{
    unsigned int carry = 0;
    unsigned int max = size;
    if (max < sourceArray->size)
        max = sourceArray->size;
    ((BitArr_5564*)(this))->resizeBitArray(max);   // 0x0055647b
    unsigned int count = max + 1;
    unsigned int i = 0;
    while (i < count) {
        unsigned int result = ((BitArray_get_t*)(this))->getBitArrayElement(i); // 0x00556446
        result += carry;
        carry = (result < carry) ? 1u : 0u;
        unsigned int srcval = ((BitArray_get_t*)(sourceArray))->getBitArrayElement(i); // 0x00556446
        result += srcval;
        carry += (result < srcval) ? 1u : 0u;
        ((BitArray*)(this))->setBitArrayElement(i, result); // 0x005564bf
        ++i;
    }
}
