
// 0x005564bf setBitArrayElement

struct BitArray {
    int* data;        // 0x00
    int cap;          // 0x04
    unsigned count;   // 0x08
    void resizeBitArray(unsigned newSize);
    void setBitArrayElement(unsigned index, int value);
};

struct BitArr_5564 { void resizeBitArray(unsigned int newCapacity); };   // 0x0055647b; definer's declaration (?resizeBitArray@BitArr_5564@@QAEXI@Z)
void BitArray::setBitArrayElement(unsigned index, int value)
{
    if (index < this->count) {
        this->data[index] = value;
        if (value == 0) {
            while (this->count != 0) {
                if (this->data[this->count - 1] != 0) return;
                --this->count;
            }
        }
    } else if (value != 0) {
        ((BitArr_5564*)(this))->resizeBitArray(index + 1);   // 0x0055647b
        for (unsigned i = this->count; i < index; i++) {
            this->data[i] = 0;
        }
        this->data[index] = value;
        this->count = index + 1;
    }
}
