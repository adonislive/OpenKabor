
struct BitArray_get_t { int getBitArrayElement(unsigned int idx); };   // definer's declaration (?getBitArrayElement@BitArray_get_t@@QAEHI@Z)
// 0x00556768 shiftBitArrayLeft
// member function, 0 stack params, do-while loop

struct BitArray {
    char pad[0x08];
    unsigned int size;  // +0x08

    void shiftLeftOne();   // 0x00556768
public: void setBitArrayElement(unsigned index, int value);   // definer's declaration (?setBitArrayElement@BitArray@@QAEXIH@Z)
};

void BitArray::shiftLeftOne()   // 0x00556768
{
    unsigned int arraySize = size;
    unsigned int carryBit = 0;
    unsigned int index = 0;
    do {
        unsigned int currentBit = ((BitArray_get_t*)this)->getBitArrayElement(index); // 0x00556446
        this->setBitArrayElement(index, carryBit + currentBit * 2); // 0x005564bf
        carryBit = currentBit >> 31;
        index++;
    } while (index <= arraySize);
}
