
struct BitArray_get_t { int getBitArrayElement(unsigned int idx); };   // definer's declaration (?getBitArrayElement@BitArray_get_t@@QAEHI@Z)
// 0x005567d8 BitArray_ShiftBitArrayRight
// member function, 1 stack arg (shift), EBX=this, EBP frame
// Loop over this->count words, shift right combining adjacent words

struct BitArr_sbr {
    int f0;
    int f4;
    int count;  // 0x8
    int getElem(unsigned idx);
    void setElem(unsigned idx, int val);
    void ShiftBitArrayRight(unsigned shift);   // 0x005567d8
};

#pragma optimize("y", off)
struct BitArray { void setBitArrayElement(unsigned index, int value); };   // definer's declaration (?setBitArrayElement@BitArray@@QAEXIH@Z)
void BitArr_sbr::ShiftBitArrayRight(unsigned shift)   // 0x005567d8
{
    unsigned wordShift = shift >> 5;
    shift = shift & 0x1f;
    unsigned i = 0;
    while (i < (unsigned)count) {
        int result = ((BitArray_get_t*)this)->getBitArrayElement(i + wordShift); // 0x00556446
        if (shift != 0) {
            int hi = ((BitArray_get_t*)this)->getBitArrayElement(i + wordShift + 1); // 0x00556446
            result = (hi << (32 - shift)) + ((unsigned)result >> shift);
        }
        ((BitArray*)this)->setBitArrayElement(i, result); // 0x005564bf
        i++;
    }
}
#pragma optimize("", on)
