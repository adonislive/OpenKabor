struct BitArray {
    char pad[0x08];
    unsigned int size;  // +0x08

    void shiftRightOne();   // 0x005567a3
public: void setBitArrayElement(unsigned index, int value);   // definer's declaration (?setBitArrayElement@BitArray@@QAEXIH@Z)
};

struct BitArray_get_t { int getBitArrayElement(unsigned int idx); };   // definer's declaration (?getBitArrayElement@BitArray_get_t@@QAEHI@Z)
void BitArray::shiftRightOne()   // 0x005567a3
{
    unsigned int index = size;
    unsigned int carryBit = 0;
    while (index) {
        index--;
        unsigned int currentBit = ((BitArray_get_t*)this)->getBitArrayElement(index); // 0x00556446
        this->setBitArrayElement(index, (currentBit >> 1) + carryBit); // 0x005564bf
        carryBit = currentBit << 31;
    }
}
