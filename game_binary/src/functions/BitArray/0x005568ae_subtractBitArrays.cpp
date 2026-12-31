
// 0x005568ae subtractBitArrays
// member function. Subtracts 'other' bit array from 'this'.

extern "C" int setBitArrayElement();   // 0x005564bf

struct BitArray_bm1 {
    char pad[8];
    unsigned int size;  // +0x8

    void setBitArrayElement(int index, int value);        // 0x005564bf; setBitArrayElement
    void subtractBitArrays(BitArray_bm1* other);
};

struct BitArray_get_t { int getBitArrayElement(unsigned int idx); };   // definer's declaration (?getBitArrayElement@BitArray_get_t@@QAEHI@Z)
struct BitArray { void setBitArrayElement(unsigned index, int value); };   // definer's declaration (?setBitArrayElement@BitArray@@QAEXIH@Z)
void BitArray_bm1::subtractBitArrays(BitArray_bm1* other)
{
    unsigned int carry = 0;
    unsigned int index = 0;
    unsigned int s = size;
    if (s > 0) {
        do {
            unsigned int otherBit = ((BitArray_get_t*)(other))->getBitArrayElement(index); // 0x00556446
            unsigned int sum = otherBit + carry;
            if (sum >= carry) {
                unsigned int thisBit = ((BitArray_get_t*)(this))->getBitArrayElement(index); // 0x00556446
                unsigned int value = thisBit - sum;
                carry = (thisBit < value) ? 1u : 0u;
                ((BitArray*)(this))->setBitArrayElement(index, value); // 0x005564bf
            }
            ++index;
        } while (index < s);
    }
}
